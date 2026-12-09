#ifndef __CANOPEN_MANAGER_H
#define __CANOPEN_MANAGER_H

/*
 * /!\ important note :
 * an example on how to use the CANopenLinux library can be found
 * in its file CO_main_basic.c.
 */

#include "CANopen.h"
#include "CO_epoll_interface.h"
#include "CO_error.h"
#include "CO_storageLinux.h"
//#include "OD.h"

int canopen_init();

int canopen_update();

int canopen_close();

#endif
