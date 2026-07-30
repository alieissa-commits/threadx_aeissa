/***************************************************************************
 * SPDX-FileCopyrightText: 2022-2026 Espressif Systems (Shanghai) CO LTD
 * SPDX-FileCopyrightText: 2026 Eclipse ThreadX contributors
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *     http://www.apache.org/licenses/LICENSE-2.0
 **************************************************************************/

/*
 * Linker script for ESP32-C6 ThreadX Bare-Metal Bring-Up
 * ESP32-C6 Unified SRAM Layout:
 *   sram_seg (SRAM) : 0x40800000 - 0x4086E610 (~441 KB, code + data + stack)
 */

ENTRY(_reset_handler)

MEMORY
{
    sram_seg (RWX) : ORIGIN = 0x40800000, LENGTH = 0x6E610
}

SECTIONS
{
    /* Single Unified SRAM Segment loaded directly by bootloader.bin */
    .text :
    {
        . = ALIGN(16);
        KEEP(*(.rodata_desc .rodata_desc.*))
        *(.entry.text)
        *(.vector_table)
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
        *(.srodata)
        *(.srodata.*)
        . = ALIGN(16);
        _etext = .;
    } > sram_seg

    /* Initialized Data Section in SRAM */
    .data :
    {
        . = ALIGN(16);
        _data_start = .;
        PROVIDE(__global_pointer$ = . + 0x800);
        *(.data)
        *(.data.*)
        *(.sdata)
        *(.sdata.*)
        . = ALIGN(16);
        _data_end = .;
    } > sram_seg

    /* Uninitialized Data Section (.bss) in SRAM */
    .bss (NOLOAD) :
    {
        . = ALIGN(16);
        _bss_start = .;
        *(.bss)
        *(.bss.*)
        *(.sbss)
        *(.sbss.*)
        *(COMMON)
        . = ALIGN(16);
        _bss_end = .;
    } > sram_seg

    PROVIDE ( end = . );
    PROVIDE ( _end = . );

    /* System Stack Allocation (4096 bytes) */
    .stack (NOLOAD) :
    {
        . = ALIGN(16);
        _stack_bottom = .;
        . += 4096;
        . = ALIGN(16);
        _stack_top = .;
    } > sram_seg

    /* Unused RAM Memory Start for ThreadX Dynamic Allocator */
    .heap (NOLOAD) :
    {
        . = ALIGN(16);
        __tx_free_memory_start = .;
    } > sram_seg
}
