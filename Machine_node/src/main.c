#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/drivers/gpio.h>

/* 1000 msec = 1 sec */
#define SLEEP_TIME_MS   500

#define LED0_NODE0 DT_ALIAS(outled)
#define RS485_NODE DT_ALIAS(uartrs485)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE0, gpios);
static const struct gpio_dt_spec uarten = GPIO_DT_SPEC_GET(RS485_NODE, gpios);

char send_buf[64];
const struct device *uart1 = DEVICE_DT_GET(DT_ALIAS(uart1));

struct uart_config uart_cfg = {
	.baudrate = 115200,
	.parity = UART_CFG_PARITY_NONE,
	.stop_bits = UART_CFG_STOP_BITS_1,
	.flow_ctrl = UART_CFG_FLOW_CTRL_NONE,
	.data_bits = UART_CFG_DATA_BITS_8,
};

uint8_t mydata[8] = { 0xA5, 0x5A, 0x83, 0x08,0x00, 0x03, 0x44, 0x01};

void send_bytes(const struct device *uart, uint8_t *data, size_t length)
{
    for (size_t i = 0; i < length; i++) {
        uart_poll_out(uart, data[i]);
    }

    printk("Device %s sent: ", uart->name);
    for (size_t i = 0; i < length; i++) {
        printk("%02X ", data[i]);
    }
    printk("\n");
}


void recv_str(const struct device *uart, char *str)
{
	char *head = str;
	char c;

	while (!uart_poll_in(uart, &c)) {
		*head++ = c;
	}
	*head = '\0';

	printk("Device %s received: \"%s\"\n", uart->name, str);
}

int main(void)
{
	int ret;
	bool led_state = true;

	if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&uarten)) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&uarten, GPIO_OUTPUT_INACTIVE);
	if (ret < 0) {
		return 0;
	}

	

	while (1) {
		ret = gpio_pin_toggle_dt(&led);
		if (ret < 0) { return 0;}

		ret = gpio_pin_set_dt(&uarten, 1);
		if (ret < 0) { return 0;}

		memcpy(send_buf, mydata, sizeof(mydata)); 
		send_bytes(uart1, (uint8_t *)send_buf, sizeof(mydata)); 

		ret = gpio_pin_set_dt(&uarten, 1);
		if (ret < 0) { return 0;}

		led_state = !led_state;
		printf("LED state: %s\n", led_state ? "ON" : "OFF");
		k_msleep(SLEEP_TIME_MS);
	}
	return 0;
}
