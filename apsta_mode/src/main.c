
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <string.h>
LOG_MODULE_REGISTER(MAIN);
#include "wifi.h"

int main(void)
{
	connect_Wifi();
	return 0;
}
