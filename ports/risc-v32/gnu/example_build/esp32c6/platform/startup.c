/***************************************************************************
 * Copyright (c) 2026 Eclipse ThreadX contributors
 *
 * Reference & Implementation Attribution:
 *   - Espressif ESP-IDF (https://github.com/espressif/esp-idf)
 *   - Zephyr RTOS ESP32-C6 Architecture (https://github.com/zephyrproject-rtos/zephyr)
 *
 * This program and the accompanying materials are made available under the
 * terms of the MIT License which is available at
 * https://opensource.org/licenses/MIT.
 *
 * SPDX-License-Identifier: MIT
 **************************************************************************/

/**************************************************************************/
/*                                                                        */
/*  ESP32-C6 Early Startup & Trap Handler Diagnostics                     */
/*                                                                        */
/*  Disables Timer Group Watchdogs, enables PCR peripheral clocks,       */
/*  configures Mask ROM USB printf routing, and provides synchronous      */
/*  exception diagnostic printing.                                        */
/*                                                                        */
/**************************************************************************/

#include "../include/esp32c6_example.h"

/* Mask ROM Function Declarations (from esp32c6.rom.ld) */
extern void ets_install_usb_printf(void);
extern int  ets_printf(const char *fmt, ...);

/* Watchdog Timer Register Addresses and Unlock Keys */
#define TIMERG0_WDTCONFIG0_REG          0x60008048UL
#define TIMERG0_WDTWPROTECT_REG         0x60008064UL

#define TIMERG1_WDTCONFIG0_REG          0x60009048UL
#define TIMERG1_WDTWPROTECT_REG         0x60009064UL

#define LP_WDT_CONFIG0_REG              (ESP32C6_LP_WDT_BASE + 0x0000)
#define LP_WDT_SW_CPU_FEED_REG          (ESP32C6_LP_WDT_BASE + 0x0014)
#define LP_WDT_WPROTECT_REG             (ESP32C6_LP_WDT_BASE + 0x0018)
#define LP_WDT_SWD_CONFIG_REG           (ESP32C6_LP_WDT_BASE + 0x001C)
#define LP_WDT_SWD_WPROTECT_REG         (ESP32C6_LP_WDT_BASE + 0x0020)
#define LP_WDT_RTC_WDT_FEED             (1UL << 31)

#define WDT_WKEY_UNLOCK                 0x50D83AA1UL

/* PCR Clock Enable Registers */
#define PCR_UART0_CONF_REG              (ESP32C6_PCR_BASE + 0x0000)
#define PCR_USB_DEVICE_CONF_REG         (ESP32C6_PCR_BASE + 0x008C)


/* --------------------------------------------------------------------------
 *  esp32c6_startup
 *
 *  Early hardware initialization called from _reset_handler in entry.S.
 * -------------------------------------------------------------------------- */

void esp32c6_startup(void)
{
    /* 1. Disable Timer Group 0 Watchdog Timer */
    REG_WRITE(TIMERG0_WDTWPROTECT_REG, WDT_WKEY_UNLOCK);
    REG_WRITE(TIMERG0_WDTCONFIG0_REG, 0);
    REG_WRITE(TIMERG0_WDTWPROTECT_REG, 0);

    /* 2. Disable Timer Group 1 Watchdog Timer */
    REG_WRITE(TIMERG1_WDTWPROTECT_REG, WDT_WKEY_UNLOCK);
    REG_WRITE(TIMERG1_WDTCONFIG0_REG, 0);
    REG_WRITE(TIMERG1_WDTWPROTECT_REG, 0);

    /* 3. Disable LP Watchdog (RTC WDT) */
    REG_WRITE(LP_WDT_WPROTECT_REG, WDT_WKEY_UNLOCK);
    REG_WRITE(LP_WDT_SW_CPU_FEED_REG, LP_WDT_RTC_WDT_FEED); /* Feed LP WDT */
    REG_WRITE(LP_WDT_CONFIG0_REG, 0);
    REG_WRITE(LP_WDT_WPROTECT_REG, 0);

    /* 4. Disable Super Watchdog (SWD) */
    REG_WRITE(LP_WDT_SWD_WPROTECT_REG, WDT_WKEY_UNLOCK);
    REG_SET_BIT(LP_WDT_SWD_CONFIG_REG, (1UL << 18) | (1UL << 30)); /* SWD_AUTO_FEED_EN (bit 18) | SWD_DISABLE (bit 30) */
    REG_WRITE(LP_WDT_SWD_WPROTECT_REG, 0);

    /* 5. Enable Peripheral Clocks in PCR (UART0 & USB Serial/JTAG: CLK_EN | BUS_CLK_EN = 5) */
    REG_WRITE(PCR_UART0_CONF_REG, 5);
    REG_WRITE(PCR_USB_DEVICE_CONF_REG, 5);

    /* 6. Route Mask ROM printf output channel to USB Serial/JTAG controller */
    ets_install_usb_printf();
}


/* --------------------------------------------------------------------------
 *  esp32c6_trap_handler
 *
 *  Synchronous exception diagnostic trap handler called from vectors.S.
 *  Prints CPU registers to USB Serial/JTAG and halts execution.
 * -------------------------------------------------------------------------- */

void esp32c6_trap_handler(uint32_t mcause, uint32_t mepc, uint32_t mtval)
{
    /* Console is already initialized (PCR clock enabled), so we can use our printf */
    esp32c6_printf("\n======================================================\n");
    esp32c6_printf(" [CPU EXCEPTION TRAP CAUGHT]\n");
    esp32c6_printf(" mcause = 0x%08x\n", mcause);
    esp32c6_printf(" mepc   = 0x%08x\n", mepc);
    esp32c6_printf(" mtval  = 0x%08x\n", mtval);
    esp32c6_printf("======================================================\n");
    esp32c6_console_flush();

    /* Spin wait to prevent reset loop */
    while (1)
    {
        __asm__ volatile("wfi");
    }
}
