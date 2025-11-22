/*
 * Copyright (c) 2021-2022 Henrik Brix Andersen <henrik@brixandersen.dk>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/can.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

/*LOG module dec*/
LOG_MODULE_REGISTER(main,LOG_LEVEL_INF);

/* Devicetree */
//#define CANBUS_NODE DT_CHOSEN(zephyr_canbus)

struct can_frame frame = {0};

static void can_tx_callback(const struct device *dev, int error, void *user_data)
{
	char *sender = (char *)user_data;

	if (error != 0) {
		printk("Sending failed [%d]\nSender: %s\n", error, sender);
	}
}

int main(void)
{

	const struct device *dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_canbus));


	int err;


	if (!device_is_ready(dev)) {
		printf("CAN device not ready");
		return 0;
	}

	if (IS_ENABLED(CONFIG_SAMPLE_CAN_BABBLING_FD_MODE)) {
		err = can_set_mode(dev, CAN_MODE_FD);
		if (err != 0) {
			printf("Error setting CAN FD mode (err %d)", err);
			return 0;
		}
	}

	err = can_start(dev);
	if (err != 0) {
		printf("Error starting CAN controller (err %d)", err);
		return 0;
	}

	if (IS_ENABLED(CONFIG_SAMPLE_CAN_BABBLING_EXT_ID)) {
		frame.flags |= CAN_FRAME_IDE;
	}

	if (IS_ENABLED(CONFIG_SAMPLE_CAN_BABBLING_RTR)) {
		frame.flags |= CAN_FRAME_RTR;
	}

	if (IS_ENABLED(CONFIG_SAMPLE_CAN_BABBLING_FD_MODE)) {
		frame.flags |= CAN_FRAME_FDF;
	}

	frame.id = 0x30;
	frame.dlc = 2;
	frame.data[0] = 0x01;
	frame.data[1] = 0x02;





	while (true) {
		
		err = can_send(dev, &frame, K_NO_WAIT, can_tx_callback,"sender 1");
		if (err != 0) {
				printf("failed to enqueue CAN frame (err %d)\n", err);
		}
		LOG_INF("CAN ID : %d, DATA: %d  %d",(int)frame.id,(int)frame.data[0], (int)frame.data[1]);
		k_msleep(1000);
		

	}

	return 0;
}
