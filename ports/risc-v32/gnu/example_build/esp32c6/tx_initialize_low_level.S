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
/*  ThreadX Low-Level Initialization for ESP32-C6 (RISC-V32 GNU)         */
/*                                                                        */
/*  This function is called by _tx_initialize_kernel_enter() to:          */
/*    1. Save the system stack pointer for ISR processing.                */
/*    2. Pass the first free RAM address to tx_application_define.        */
/*    3. Set up machine interrupt posture (mstatus, mie).                 */
/*    4. Install the trap vector table (_vector_table) in mtvec.          */
/*                                                                        */
/**************************************************************************/

#define MSTATUS_MIE     0x00000008      /* Machine Interrupt Enable bit   */
#define MSTATUS_MPIE    0x00000080      /* Machine Previous Interrupt En  */
#define MSTATUS_MPP_M   0x00001800      /* Machine Previous Privilege = M */
#define MIE_MEIE        0x00000800      /* Machine External Interrupt En  */

    .section .text
    .align 4
    .global _tx_initialize_low_level
    .type _tx_initialize_low_level, @function

_tx_initialize_low_level:

    /* 1. Save system stack pointer for ISR processing */
    la      t0, _tx_thread_system_stack_ptr
    sw      sp, 0(t0)

    /* 2. Save first free RAM memory address for tx_application_define */
    la      t0, __tx_free_memory_start
    la      t1, _tx_initialize_unused_memory
    sw      t0, 0(t1)

    /* 3. Configure mstatus:
          - Clear MIE so global machine interrupts remain disabled here.
          - Set MPP=M (CPU returns to M-mode after mret) and MPIE=1
            so that the first mret in tx_thread_schedule re-enables MIE. */
    li      t0, MSTATUS_MIE
    csrrc   zero, mstatus, t0
    li      t0, (MSTATUS_MPP_M | MSTATUS_MPIE)
    csrrs   zero, mstatus, t0

    /* 4. Install the trap vector BEFORE enabling any interrupt source.
          The vector must be valid before mie.MEIE is set so that any
          unexpected early interrupt has a defined handler. */
    la      t0, _vector_table
    csrw    mtvec, t0

    /* 5. Enable Machine External Interrupts in mie.
          Global MIE (mstatus.MIE) is still 0; the first mret from
          tx_thread_schedule will set it via MPIE→MIE promotion. */
    li      t0, MIE_MEIE
    csrrs   zero, mie, t0

    ret

    .size _tx_initialize_low_level, . - _tx_initialize_low_level
