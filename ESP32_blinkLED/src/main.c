
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/can.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <stdio.h>
#include <string.h>
#include <zephyr/logging/log.h>
#include <stdint.h>
#include <zephyr/drivers/uart.h>



#define ANSI_GREEN   "\x1b[32m"
#define ANSI_RESET   "\x1b[0m"

#define SLEEP_TIME_MS   250
#define LED0_NODE0 DT_ALIAS(led0)
#define LED0_NODE1 DT_ALIAS(led1)

LOG_MODULE_REGISTER(LED, LOG_LEVEL_INF);

static const struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(LED0_NODE0, gpios);
static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED0_NODE1, gpios);
const struct device *uart2 = DEVICE_DT_GET(DT_ALIAS(myuart2));


uint8_t mydata[8] = { 0xA5, 0x5A, 0x83, 0x08,0x00, 0x03, 0x44, 0x01};


struct uart_config uart_cfg = {
	.baudrate = 115200,
	.parity = UART_CFG_PARITY_NONE,
	.stop_bits = UART_CFG_STOP_BITS_1,
	.flow_ctrl = UART_CFG_FLOW_CTRL_NONE,
	.data_bits = UART_CFG_DATA_BITS_8,
};


void send_bytes(const struct device *uart, uint8_t *data, size_t length)
{
    for (size_t i = 0; i < length; i++) {
        uart_poll_out(uart, data[i]);
    }

    printf("Device %s sent: ", uart->name);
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

	printf("Device %s received: \"%s\"\n", uart->name, str);
}


int main(void)
{

	bool led_state = true;

	if (!gpio_is_ready_dt(&led0) || !gpio_is_ready_dt(&led1)) {
		return 0;
	}

	gpio_pin_configure_dt(&led0, GPIO_OUTPUT_ACTIVE);
	gpio_pin_configure_dt(&led1, GPIO_OUTPUT_ACTIVE);


	char send_buf[64];
	char recv_buf[64];

	while (1) {

		gpio_pin_toggle_dt(&led0);
		gpio_pin_toggle_dt(&led1);
		led_state = !led_state;
		LOG_INF(ANSI_GREEN "LED state: %d" ANSI_RESET,led_state);
		k_msleep(SLEEP_TIME_MS);

		memcpy(send_buf, mydata, sizeof(mydata)); 
		send_bytes(uart2, (uint8_t *)send_buf, sizeof(mydata)); 

	
		recv_str(uart2, recv_buf);

		k_sleep(K_MSEC(700));
	}
	return 0;
}
