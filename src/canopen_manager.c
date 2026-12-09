#include "canopen_manager.h"

#include "301/CO_NMT_Heartbeat.h"
#include "301/CO_driver.h"
#include "CO_epoll_interface.h"
#include "OD.h"

#include <net/if.h>
#include <stdarg.h>
#include <syslog.h>
#include <threads.h>

// https://canopennode.github.io

// using a simple single-thread config for now

#define REFRESH_INTERVAL 100000
#define NODE_ID 1

/* default values for CO_CANopenInit() */
#ifndef NMT_CONTROL
#define NMT_CONTROL                                                            \
	CO_NMT_STARTUP_TO_OPERATIONAL                                              \
	| CO_NMT_ERR_ON_ERR_REG | CO_ERR_REG_GENERIC_ERR | CO_ERR_REG_COMMUNICATION
#endif
#ifndef FIRST_HB_TIME
#define FIRST_HB_TIME 500
#endif
#ifndef SDO_SRV_TIMEOUT_TIME
#define SDO_SRV_TIMEOUT_TIME 1000
#endif
#ifndef SDO_CLI_TIMEOUT_TIME
#define SDO_CLI_TIMEOUT_TIME 500
#endif
#ifndef SDO_CLI_BLOCK
#define SDO_CLI_BLOCK false
#endif
#ifndef OD_STATUS_BITS
#define OD_STATUS_BITS NULL
#endif

static char *_can_device_name = "can0";

// socketcan ptr
static CO_CANptrSocketCan_t _can_ptr = {0};
// the canopen object
CO_t *_co = NULL;
static CO_epoll_t _epoll_handle;

void log_printf(int priority, const char *format, ...)
{
	va_list ap;

	va_start(ap, format);
	vsyslog(priority, format, ap);
	va_end(ap);

		char buf[200];
		time_t timer;
		struct tm* tm_info;
		size_t len;

		timer = time(NULL);
		tm_info = localtime(&timer);
		len = strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S: ", tm_info);

		va_start(ap, format);
		vsnprintf(buf + len, sizeof(buf) - len - 2, format, ap);
		va_end(ap);

		printf("[CANopenNode] log :\n%s\n", buf);
}

int canopen_init()
{

	CO_ReturnError_t err;

	err = CO_epoll_create(&_epoll_handle, REFRESH_INTERVAL);
	if (err != CO_ERROR_NO) { return 1; }

	_can_ptr.can_ifindex = if_nametoindex(_can_device_name);
	_can_ptr.epoll_fd = _epoll_handle.epoll_fd;

	if (_can_ptr.can_ifindex == 0)
	{
		// could not obtain device
		return 2;
	}

	CO_config_t *config_ptr = NULL;
	uint32_t heap_memory_used = 0;

	_co = CO_new(config_ptr, &heap_memory_used);
	if (_co == NULL) { return 3; }

	CO_CANsetConfigurationMode((void *)&_can_ptr);

	// shut down the can before configuration
	CO_CANmodule_disable(_co->CANmodule);

	/* initialize CANopen */

	err = CO_CANinit(_co, (void *)&_can_ptr, 0 /* bit rate not used */);
	if (err != CO_ERROR_NO) { return 4; }

	uint32_t err_info;
	err = CO_CANopenInit(_co,				   /* CANopen object */
						 NULL,				   /* alternate NMT */
						 NULL,				   /* alternate em */
						 OD,				   /* Object dictionary */
						 OD_STATUS_BITS,	   /* Optional OD_statusBits */
						 NMT_CONTROL,		   /* CO_NMT_control_t */
						 FIRST_HB_TIME,		   /* firstHBTime_ms */
						 SDO_SRV_TIMEOUT_TIME, /* SDOserverTimeoutTime_ms */
						 SDO_CLI_TIMEOUT_TIME, /* SDOclientTimeoutTime_ms */
						 SDO_CLI_BLOCK,		   /* SDOclientBlockTransfer */
						 NODE_ID, &err_info);

	if (err != CO_ERROR_NO && err != CO_ERROR_NODE_ID_UNCONFIGURED_LSS)
	{
		if (err == CO_ERROR_OD_PARAMETERS)
		{
			log_printf(LOG_CRIT, DBG_OD_ENTRY, err_info);
		}
		else
		{
			log_printf(LOG_CRIT, DBG_CAN_OPEN, "CO_CANopenInit()", err);
		}
		return 5;
	}

	/* initialize part of threadMain and callbacks */
	CO_epoll_initCANopenMain(&_epoll_handle, _co);

	/* start CAN */
	CO_CANsetNormalMode(_co->CANmodule);

	return 0;
}

int canopen_update()
{
	CO_NMT_reset_cmd_t reset;

	CO_epoll_wait(&_epoll_handle);

	CO_epoll_processMain(&_epoll_handle, _co, 0, &reset);

	CO_epoll_processLast(&_epoll_handle);

	if (reset != CO_RESET_NOT)
	{
		return 1;
	}

	return 0;
}

int canopen_close()
{
	CO_epoll_close(&_epoll_handle);
	CO_CANsetConfigurationMode((void *)&_can_ptr);
	CO_delete(_co);

	return 0;
}
