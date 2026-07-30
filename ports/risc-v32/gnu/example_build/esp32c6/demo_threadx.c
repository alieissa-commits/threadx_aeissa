/***************************************************************************
 * Copyright (c) 2024 Microsoft Corporation
 * Copyright (c) 2026 Eclipse ThreadX contributors
 *
 * This program and the accompanying materials are made available under the
 * terms of the MIT License which is available at
 * https://opensource.org/licenses/MIT.
 *
 * SPDX-License-Identifier: MIT
 **************************************************************************/

/**************************************************************************/
/*                                                                        */
/*  ESP32-C6 Eclipse ThreadX Bare-Metal Bring-Up Example                  */
/*                                                                        */
/*  Demonstrates multi-thread scheduling, kernel ticks, mutexes, queues,   */
/*  and hardware SYSTIMER interrupt integration on ESP32-C6.              */
/*                                                                        */
/**************************************************************************/

#include "tx_api.h"
#include "include/esp32c6_example.h"

/* Direct non-blocking console logging (bypasses Mask ROM) */
#define ets_printf esp32c6_printf

/* Define Thread Stacks and Objects */
#define DEMO_STACK_SIZE         2048

static TX_THREAD        thread_high;
static TX_THREAD        thread_mid;
static TX_THREAD        thread_low;

static UCHAR            stack_high[DEMO_STACK_SIZE];
static UCHAR            stack_mid[DEMO_STACK_SIZE];
static UCHAR            stack_low[DEMO_STACK_SIZE];

static TX_MUTEX         demo_mutex;
static TX_QUEUE         demo_queue;
static ULONG            queue_storage[16];

static ULONG            thread_high_counter = 0;
static ULONG            thread_mid_counter  = 0;
static ULONG            thread_low_counter  = 0;


/* --------------------------------------------------------------------------
 *  High Priority Thread (Priority 4)
 * -------------------------------------------------------------------------- */

void thread_high_entry(ULONG thread_input)
{
    (void)thread_input;
    ets_printf("[ThreadX] High priority thread started.\n");
    esp32c6_console_flush();

    while (1)
    {
        thread_high_counter++;

        /* Sleep for 50 ThreadX ticks (500 ms at 100 Hz tick rate) */
        tx_thread_sleep(50);

        /* Send message to queue for Medium priority thread */
        tx_queue_send(&demo_queue, &thread_high_counter, TX_NO_WAIT);

        /* Toggle onboard LED (GPIO 8) to visually demonstrate execution */
        esp32c6_gpio_toggle_led();

        ets_printf("[ThreadX] Tick! High-priority thread counter: %lu\n", thread_high_counter);
        esp32c6_console_flush();
    }
}


/* --------------------------------------------------------------------------
 *  Medium Priority Thread (Priority 8)
 * -------------------------------------------------------------------------- */

void thread_mid_entry(ULONG thread_input)
{
    ULONG received_msg = 0;
    (void)thread_input;
    ets_printf("[ThreadX] Medium priority thread started.\n");

    while (1)
    {
        /* Wait for message from Queue */
        if (tx_queue_receive(&demo_queue, &received_msg, TX_WAIT_FOREVER) == TX_SUCCESS)
        {
            thread_mid_counter++;
            ets_printf("[ThreadX] Queue message %lu received successfully by Mid thread.\n", received_msg);
            esp32c6_console_flush();
        }
    }
}


/* --------------------------------------------------------------------------
 *  Low Priority Thread (Priority 16)
 * -------------------------------------------------------------------------- */

void thread_low_entry(ULONG thread_input)
{
    (void)thread_input;
    ets_printf("[ThreadX] Low priority thread started.\n");
    esp32c6_console_flush();

    while (1)
    {
        /* Acquire Mutex */
        if (tx_mutex_get(&demo_mutex, TX_WAIT_FOREVER) == TX_SUCCESS)
        {
            thread_low_counter++;
            tx_thread_sleep(10);
            tx_mutex_put(&demo_mutex);
        }
    }
}


/* --------------------------------------------------------------------------
 *  tx_application_define
 *
 *  Called by ThreadX kernel initialization to create application objects.
 * -------------------------------------------------------------------------- */

void tx_application_define(void *first_unused_memory)
{
    (void)first_unused_memory;

    ets_printf("[ThreadX] Initializing ThreadX application objects...\n");
    esp32c6_console_flush();

    /* Create Mutex */
    tx_mutex_create(&demo_mutex, "Demo Mutex", TX_NO_INHERIT);

    /* Create Queue */
    tx_queue_create(&demo_queue, "Demo Queue", TX_1_ULONG, queue_storage, sizeof(queue_storage));

    /* Create High Priority Thread (Priority 4) */
    tx_thread_create(&thread_high, "Thread High", thread_high_entry, 0,
                     stack_high, DEMO_STACK_SIZE,
                     4, 4, TX_NO_TIME_SLICE, TX_AUTO_START);

    /* Create Medium Priority Thread (Priority 8) */
    tx_thread_create(&thread_mid, "Thread Mid", thread_mid_entry, 0,
                     stack_mid, DEMO_STACK_SIZE,
                     8, 8, TX_NO_TIME_SLICE, TX_AUTO_START);

    /* Create Low Priority Thread (Priority 16) */
    tx_thread_create(&thread_low, "Thread Low", thread_low_entry, 0,
                     stack_low, DEMO_STACK_SIZE,
                     16, 16, TX_NO_TIME_SLICE, TX_AUTO_START);

    ets_printf("[ThreadX] Application initialization complete. Starting kernel!\n");
    esp32c6_console_flush();
}


/* --------------------------------------------------------------------------
 *  main
 *
 *  C entry point called from entry.S _reset_handler.
 * -------------------------------------------------------------------------- */

int main(void)
{
    /* 1. Initialize Console Logging (USB Serial/JTAG) */
    esp32c6_console_init();
    ets_printf("\n======================================================\n");
    ets_printf(" Eclipse ThreadX Bare-Metal Bring-Up on ESP32-C6\n");
    ets_printf("======================================================\n");
    esp32c6_console_flush();

    /* 2. Initialize PLIC Interrupt Controller & Routing */
    esp32c6_interrupt_init();

    /* 3. Initialize GPIO Output for LED */
    esp32c6_gpio_init();

    /* 4. Initialize Hardware SYSTIMER for 100 Hz ThreadX Kernel Tick */
    esp32c6_systimer_init();

    /* 5. Enter ThreadX Real-Time Kernel */
    tx_kernel_enter();

    return 0;
}
