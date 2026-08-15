/*
 * Copyright (c) 2017 Linaro Limited
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/__assert.h>
#include <string.h>

// thread stack size 
#define THREAD1_STACK 512
#define THREAD2_STACK 512

//declare stack area for thread 1
K_THREAD_STACK_DEFINE(thread1_stack,THREAD1_STACK);

//declare stack area for thread 2
K_THREAD_STACK_DEFINE(thread2_stack,THREAD2_STACK);

//decelare thread data store
static struct k_thread thread_1;
static struct k_thread thread_2;

void thread1_start(void *arg_1, void *arg_2, void *arg_3){
	printk("Thread 1 has been started !! \n");

	while(1){
		printk("thread is running in loop - 1.\n");
		k_msleep(1000);
	}
	
}

void thread2_start(void *arg_1, void *arg_2, void *arg_3){
	printk("Thread 2 has been started !! \n");

	while(1){
		printk("thread is running in loop - 2.\n");
		k_msleep(500);
	}
	
}


int main(void){

	k_tid_t thread1_id;
	k_tid_t thread2_id;

	thread1_id = k_thread_create(&thread_1,
		thread1_stack,
		K_THREAD_STACK_SIZEOF(thread1_stack),
		thread1_start,
		NULL,
		NULL,
		NULL,
		7,
		0,
		K_NO_WAIT
	);

	thread2_id = k_thread_create(&thread_2,
		thread2_stack,
		K_THREAD_STACK_SIZEOF(thread2_stack),
		thread2_start,
		NULL,
		NULL,
		NULL,
		8,
		0,
		K_NO_WAIT
	);

	return 0;
}