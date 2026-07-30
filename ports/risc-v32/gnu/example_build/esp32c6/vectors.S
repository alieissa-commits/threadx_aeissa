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
/*  ESP32-C6 RISC-V Trap Vector & External Interrupt Handler              */
/*                                                                        */
/*  Follows the ThreadX RISC-V 32-bit GNU Port Contract:                  */
/*    1. _trap_handler reads mcause to distinguish interrupts vs traps.   */
/*    2. On interrupt, allocates 32-word stack frame and saves RA:        */
/*       addi sp, sp, -32*4                                               */
/*       sw   ra, 28*4(sp)                                                */
/*    3. Calls _tx_thread_context_save to save scratch registers and      */
/*       switch to the system stack (_tx_thread_system_stack_ptr).        */
/*    4. Calls C dispatcher esp32c6_interrupt_dispatch() on system stack. */
/*    5. Jumps to _tx_thread_context_restore for preemption evaluation.   */
/*                                                                        */
/**************************************************************************/

    .section .vector_table, "ax"
    .global _vector_table
    .align 4
_vector_table:
    /* Direct vector table entry point for all traps & interrupts */
    j       _trap_handler

    .global _trap_handler
    .align 4
_trap_handler:
    /* Read mcause register to check if interrupt (bit 31 set) or exception */
    csrr    a0, mcause

    /* If bit 31 is set, mcause is negative -> branch to external interrupt handler */
    bltz    a0, _external_interrupt_handler

    /* ----------------------------------------------------------------------
     * Synchronous CPU Exception Handling
     * ---------------------------------------------------------------------- */
    csrr    a1, mepc
    csrr    a2, mtval
    /* Pass mcause (a0), mepc (a1), mtval (a2) to C trap handler for diagnostic output */
    call    esp32c6_trap_handler

_exception_infinite_loop:
    wfi
    j       _exception_infinite_loop


    .global _external_interrupt_handler
    .align 4
_external_interrupt_handler:
    /* ----------------------------------------------------------------------
     * External Interrupt Handling (ThreadX RV32 Port Contract)
     * ---------------------------------------------------------------------- */

    /* Step 1: Allocate 32-word (128-byte) stack frame on current stack */
    addi    sp, sp, -32*4

    /* Step 2: Save return address in frame (offset 28*4 = 112 bytes) */
    sw      ra, 28*4(sp)

    /* Step 3: Save context and switch stack */
    /* _tx_thread_context_save saves scratch registers (t0-t6, a0-a7, s0),
       increments system_state, saves thread SP to TCB, and switches SP
       to system stack (_tx_thread_system_stack_ptr). */
    call    _tx_thread_context_save

    /* Step 4: Dispatch interrupt on system stack */
    /* Calls C-level dispatcher which claims the PLIC interrupt,
       invokes the registered handler, and clears edge interrupts. */
    call    esp32c6_interrupt_dispatch

    /* Step 5: Restore context and evaluate preemption */
    /* Jumps to _tx_thread_context_restore (does NOT return).
       Decrements system_state, checks for thread preemption, and either
       returns via mret to interrupted thread or resumes higher-prio thread. */
    j       _tx_thread_context_restore

    .size _vector_table, . - _vector_table
