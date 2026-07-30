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
/*  ESP32-C6 Console Output via USB Serial/JTAG                           */
/*                                                                        */
/*  All output goes through the USB Serial/JTAG endpoint FIFO.            */
/*  This is the only output path used by the example; UART0 is not        */
/*  initialised here so that the UART peripheral remains available for     */
/*  SampleX if needed.                                                     */
/*                                                                        */
/*  ROM symbols used (from esp32c6.rom.ld):                               */
/*    ets_install_usb_printf  = 0x40000a70                                */
/*    ets_printf              = 0x40000028                                 */
/*                                                                        */
/*  The ROM functions are only called from esp32c6_startup() (the early   */
/*  trap-handler diagnostics path).  All normal application output uses   */
/*  esp32c6_printf() which writes directly to the FIFO registers and      */
/*  does not call back into the ROM.                                       */
/*                                                                        */
/**************************************************************************/

#include "../include/esp32c6_example.h"

#include <stdarg.h>
#include <stdio.h>

/* --------------------------------------------------------------------------
 *  USB Serial/JTAG FIFO helpers
 *
 *  EP1_CONF register bits (from USB Serial/JTAG TRM):
 *    Bit 1 (SERIAL_IN_EP_DATA_FREE): 1 = IN endpoint FIFO has free space
 *    Bit 0 (WR_DONE):                write 1 to commit bytes and flush USB packet
 * -------------------------------------------------------------------------- */

#define USB_JTAG_FIFO_FREE_BIT  (1UL << 1)
#define USB_JTAG_WR_DONE_BIT    (1UL << 0)


/* --------------------------------------------------------------------------
 *  esp32c6_console_init
 *
 *  Nothing to configure for the USB Serial/JTAG path \u2014 the endpoint is
 *  ready as soon as the PCR clock is enabled in esp32c6_startup().
 *  The function is kept so callers do not need to change when a future
 *  port adds optional UART fallback.
 * -------------------------------------------------------------------------- */

void esp32c6_console_init(void)
{
    /* USB Serial/JTAG is ready after PCR clocks are enabled in startup.
       No additional configuration is required for basic TX. */
}


/* --------------------------------------------------------------------------
 *  esp32c6_console_putc
 *
 *  Write a single character to the USB Serial/JTAG IN-endpoint FIFO.
 *  Expands bare LF to CR+LF so output is readable on any terminal.
 *  The write is non-blocking: if the FIFO is full the character is silently
 *  dropped.  This is intentional \u2014 blocking in an ISR or early startup
 *  would deadlock if the USB host is not connected.
 * -------------------------------------------------------------------------- */

void esp32c6_console_putc(char c)
{
    if (!(REG_READ(USB_SERIAL_JTAG_EP1_CONF_REG) & USB_JTAG_FIFO_FREE_BIT))
    {
        return; /* FIFO full \u2014 drop character rather than block */
    }

    if (c == '\n')
    {
        REG_WRITE(USB_SERIAL_JTAG_EP1_REG, (uint32_t)'\r');
    }

    REG_WRITE(USB_SERIAL_JTAG_EP1_REG, (uint32_t)c);

    /* Commit the byte(s) so the USB core sends the packet promptly. */
    REG_SET_BIT(USB_SERIAL_JTAG_EP1_CONF_REG, USB_JTAG_WR_DONE_BIT);
}


/* --------------------------------------------------------------------------
 *  esp32c6_console_puts
 *
 *  Write a null-terminated string one character at a time.
 * -------------------------------------------------------------------------- */

void esp32c6_console_puts(const char *str)
{
    if (str == (const char *)0)
    {
        return;
    }

    for (const char *p = str; *p != '\0'; p++)
    {
        esp32c6_console_putc(*p);
    }
}


/* --------------------------------------------------------------------------
 *  esp32c6_console_flush
 *
 *  Signal the USB core to dispatch any buffered bytes immediately.
 *  Call after a burst of esp32c6_console_putc() calls when you need the
 *  data visible on the host before continuing.
 * -------------------------------------------------------------------------- */

void esp32c6_console_flush(void)
{
    REG_SET_BIT(USB_SERIAL_JTAG_EP1_CONF_REG, USB_JTAG_WR_DONE_BIT);
}


/* --------------------------------------------------------------------------
 *  esp32c6_printf
 *
 *  Formatted output using a stack-local buffer.  Safe to call from any
 *  context (ISR, startup, thread) because it uses no heap and no locks.
 *  Truncates to ESP32C6_CONSOLE_PRINTF_BUFSZ - 1 characters.
 * -------------------------------------------------------------------------- */

#define ESP32C6_CONSOLE_PRINTF_BUFSZ    256U

int esp32c6_printf(const char *fmt, ...)
{
    char    buf[ESP32C6_CONSOLE_PRINTF_BUFSZ];
    va_list args;
    int     len;

    va_start(args, fmt);
    len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    if (len > 0)
    {
        esp32c6_console_puts(buf);
    }

    return len;
}
