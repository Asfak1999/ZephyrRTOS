/* main.c - Application main entry point */

/*
 * Copyright (c) 2015-2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/types.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/bluetooth/services/bas.h>
#include <zephyr/bluetooth/services/cts.h>
#include <zephyr/bluetooth/services/hrs.h>
#include <zephyr/bluetooth/services/ias.h>


static uint8_t led_state = false;
uint8_t batteryLevel = 0;
uint16_t testValue = 0;
uint16_t my = 0;

struct bt_uuid_128 my_charec_uuid = BT_UUID_INIT_128(BT_UUID_128_ENCODE(0x6345a4dc, 0x52a8, 0x4886,0x9345, 0xe57563e3ab40));

#define MY_SRVC_UUID \
	BT_UUID_128_ENCODE(0xa03836dc, 0x92b1, 0x42f4, 0xba1c, 0x0a1ec4e79725)
struct bt_uuid_128 my_srvc_uuid = BT_UUID_INIT_128(MY_SRVC_UUID);

static ssize_t write_my_state(struct bt_conn *conn,const struct bt_gatt_attr *attr, const void *buf,
							   uint16_t len, uint16_t offset, uint8_t flags)
{
	uint8_t *val = attr->user_data;
	*val = *((uint8_t *)buf);
	return len;
}

static ssize_t read_my_state(struct bt_conn *conn,
							  const struct bt_gatt_attr *attr, void *buf,
							  uint16_t len, uint16_t offset)
{
	const uint8_t *val = attr->user_data;
	printk("Value 0x%x read.\n", *val);
	return bt_gatt_attr_read(conn, attr, buf, len, offset, val, sizeof(*val));

}


BT_GATT_SERVICE_DEFINE(
	my_svc, BT_GATT_PRIMARY_SERVICE(&my_srvc_uuid),
	BT_GATT_CHARACTERISTIC(&my_charec_uuid.uuid,
						   BT_GATT_CHRC_READ | BT_GATT_CHRC_WRITE | BT_GATT_CHRC_NOTIFY,
						   BT_GATT_PERM_READ | BT_GATT_PERM_WRITE ,
						   read_my_state, write_my_state, &my), 
						
	BT_GATT_CCC(NULL,BT_GATT_PERM_READ | BT_GATT_PERM_WRITE));








// Service and Characteristics UUIDs
static struct bt_uuid_128 led_state_char_uuid = BT_UUID_INIT_128(
	BT_UUID_128_ENCODE(0x9c85a726, 0xb7f1, 0x11ec, 0xb909, 0x0242ac120002));

#define LED_SERVICE_UUID_VAL \
	BT_UUID_128_ENCODE(0xf7547938, 0x68ba, 0x11ec, 0x90d6, 0x0242ac120003)

static struct bt_uuid_128 led_svc_uuid =
	BT_UUID_INIT_128(LED_SERVICE_UUID_VAL);
	


static ssize_t write_led_state(struct bt_conn *conn,const struct bt_gatt_attr *attr, const void *buf,
							   uint16_t len, uint16_t offset, uint8_t flags)
{
	uint8_t *val = attr->user_data;
	*val = *((uint8_t *)buf);

	printk("Value 0x%x written.\n", *val);
	printk("Current LED state %s - turning LED %s\n", led_state ? "off" : "on",
		   led_state ? "on" : "off");

	//gpio_pin_set_dt(&led, led_state);
	return len;
}

static ssize_t read_led_state(struct bt_conn *conn,
							  const struct bt_gatt_attr *attr, void *buf,
							  uint16_t len, uint16_t offset)
{
	const uint8_t *val = attr->user_data;
	printk("Value 0x%x read.\n", *val);
	
	return bt_gatt_attr_read(conn, attr, buf, len, offset, val, sizeof(*val));
	//return bt_gatt_attr_read(conn, attr, buf, len, offset, &testValue, sizeof(testValue));

}

BT_GATT_SERVICE_DEFINE(
	led_svc, BT_GATT_PRIMARY_SERVICE(&led_svc_uuid),
	BT_GATT_CHARACTERISTIC(&led_state_char_uuid.uuid,
						   BT_GATT_CHRC_READ | BT_GATT_CHRC_WRITE | BT_GATT_CHRC_NOTIFY,
						   BT_GATT_PERM_READ | BT_GATT_PERM_WRITE ,
						   read_led_state, write_led_state, &testValue), 
						
	BT_GATT_CCC(NULL,BT_GATT_PERM_READ | BT_GATT_PERM_WRITE));




// Advertisement Data
static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
		BT_DATA_BYTES(BT_DATA_UUID128_ALL, LED_SERVICE_UUID_VAL),
		
};

static const struct bt_data sd[] = {
	BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME, sizeof(CONFIG_BT_DEVICE_NAME) - 1),
	BT_DATA_BYTES(BT_DATA_UUID128_ALL, MY_SRVC_UUID),
};









static void start_adv(void)
{
	int err;

	err = bt_le_adv_start(BT_LE_ADV_CONN_FAST_1, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
	if (err) {
		printk("Advertising failed to start (err %d)\n", err);
	} else {
		printk("Advertising successfully started\n");
	}
}


static void connected(struct bt_conn *conn, uint8_t err) {
	char addr[BT_ADDR_LE_STR_LEN];
	bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));
	if (err) 
	{
		printk("Connection failed (err 0x%02x)\n", err);
	} 
	
	printk("Connected %s\n", addr);

	if (bt_conn_set_security(conn, BT_SECURITY_L4)) 
	{
		printk("Failed to set security\n");
	}
    
}

static void disconnected(struct bt_conn *conn, uint8_t reason) {
  printk("Disconnected (reason 0x%02x)\n", reason);
}



static void identity_resolved(struct bt_conn *conn, const bt_addr_le_t *rpa,
			      const bt_addr_le_t *identity)
{
	char addr_identity[BT_ADDR_LE_STR_LEN];
	char addr_rpa[BT_ADDR_LE_STR_LEN];

	bt_addr_le_to_str(identity, addr_identity, sizeof(addr_identity));
	bt_addr_le_to_str(rpa, addr_rpa, sizeof(addr_rpa));

	printk("Identity resolved %s -> %s\n", addr_rpa, addr_identity);
}

static void security_changed(struct bt_conn *conn, bt_security_t level,
			     enum bt_security_err err)
{
	char addr[BT_ADDR_LE_STR_LEN];

	bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

	if (!err) {
		printk("Security changed: %s level %u\n", addr, level);
	} else {
		printk("Security failed: %s level %u err %s(%d)\n", addr, level,
		       bt_security_err_to_str(err), err);
	}
}

BT_CONN_CB_DEFINE(conn_callbacks) = {
	.connected = connected,
	.disconnected = disconnected,
	.recycled = start_adv,
	.identity_resolved = identity_resolved,
	.security_changed = security_changed,
};


static void auth_passkey_display(struct bt_conn *conn, unsigned int passkey)
{
	char addr[BT_ADDR_LE_STR_LEN];

	bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

	printk("Passkey for %s: %06u\n", addr, passkey);
}

static void auth_cancel(struct bt_conn *conn)
{
	char addr[BT_ADDR_LE_STR_LEN];

	bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

	printk("Pairing cancelled: %s\n", addr);
}

static void pairing_complete(struct bt_conn *conn, bool bonded)
{
	printk("Pairing Complete\n");
}

static void pairing_failed(struct bt_conn *conn, enum bt_security_err reason)
{
	printk("Pairing Failed (%d). Disconnecting.\n", reason);
	bt_conn_disconnect(conn, BT_HCI_ERR_AUTH_FAIL);
}

static struct bt_conn_auth_cb auth_cb_display = {
	.passkey_display = auth_passkey_display,
	.passkey_entry = NULL,
	.cancel = auth_cancel,
};
static struct bt_conn_auth_info_cb auth_cb_info = {
	.pairing_complete = pairing_complete,
	.pairing_failed = pairing_failed,
};


int main(void)
{
	int err;

	err = bt_enable(NULL);
	if (err) {
		printk("Bluetooth init failed (err %d)\n", err);
		return 0;
	}

	printk("Bluetooth initialized\n");

	bt_conn_auth_cb_register(&auth_cb_display);
	bt_conn_auth_info_cb_register(&auth_cb_info);

	start_adv();




	while (1) {

		bt_bas_set_battery_level(++batteryLevel);
		if(batteryLevel >= 100) batteryLevel = 0;

		testValue++;
		my++;

		bt_gatt_notify(NULL,&led_svc.attrs[2],&testValue, sizeof(testValue));

	
        bt_gatt_notify(NULL, &my_svc.attrs[2], &my, sizeof(my));

		k_sleep(K_SECONDS(1));

	}
	return 0;
}
