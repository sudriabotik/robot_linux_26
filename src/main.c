
#include "canopen_manager.h"
#include <unistd.h>

int main(int argc, char* argv[])
{
	int err;
	err = canopen_init();
	if (err != 0)
	{
		printf("canopen init failed with err %i\n", err);
		return 1;
	}

	for (int i = 0; i < 100; i++)
	{
		if (canopen_update() != 0)
		{
			printf("reset\f");
			break;
		}
		usleep(100000);
	}

	err = canopen_close();
	if (err != 0)
	{
		printf("canopen close failed with err %i\n", err);
		return 1;
	}

	
	return 0;
}
