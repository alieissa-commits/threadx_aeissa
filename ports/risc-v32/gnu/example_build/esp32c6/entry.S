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
/*  ESP32-C6 Bare-Metal Reset Handler Entry                               */
/*                                                                        */
/*  Accepted control from the Espressif 2nd-stage bootloader:             */
/*    1. Disables interrupts.                                             */
/*    2. Initializes SP and GP pointers.                                  */
/*    3. Zeroes out the .bss memory section.                              */
/*    4. Calls esp32c6_startup() for early hardware setup.               */
/*    5. Calls main() application entry.                                  */
/*                                                                        */
/**************************************************************************/

    .section .entry.text, "ax"
    .global _reset_handler
    .type _reset_handler, @function

_reset_handler:
    /* Disable interrupts globally upon entry */
    csrci   mstatus, 0x08

    /* Set up stack pointer (sp) from linker script */
    la      sp, _stack_top

    /* Set up global pointer (gp) for medany data access relaxation */
    .option push
    .option norelax
    la      gp, __global_pointer$
    .option pop

    /* Zero out .bss memory section */
    la      t0, _bss_start
    la      t1, _bss_end
_bss_zero_loop:
    bgeu    t0, t1, _bss_zero_done
    sw      zero, 0(t0)
    addi    t0, t0, 4
    j       _bss_zero_loop
_bss_zero_done:

    /* Perform early hardware initialization (disable Watchdogs & enable PCR clocks) */
    call    esp32c6_startup

    /* Call main application entry */
    call    main

_reset_infinite_loop:
    wfi
    j       _reset_infinite_loop

    .size _reset_handler, . - _reset_handler
