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
/*  ESP32-C6 PLIC Interrupt Controller and Dispatch Table                 */
/*                                                                        */
/*  Provides a small interrupt dispatch table for the ESP32-C6 example.   */
/*  Peripheral interrupt sources are routed through the Interrupt Matrix   */
/*  to CPU interrupt lines (0-31), which are decoded by the PLIC.         */
/*                                                                        */
/*  The dispatch model follows the Zephyr ESP32-C6 pattern:               */
/*    1. Assembly trap entry reads mcause and calls context_save.         */
/*    2. Assembly calls esp32c6_interrupt_dispatch() on the system stack. */
/*    3. This C function reads PLIC_MXINT_CLAIM_REG to identify the      */
/*       highest-priority pending CPU interrupt line.                     */
/*    4. The registered handler is called.                                */
/*    5. Edge interrupts are cleared in PLIC_MXINT_CLEAR_REG.            */
/*    6. Assembly jumps to context_restore for preemption evaluation.     */
/*                                                                        */
/**************************************************************************/

#include "../include/esp32c6_example.h"


/* --------------------------------------------------------------------------
 *  ISR Dispatch Table
 * -------------------------------------------------------------------------- */

typedef struct
{
    c6_example_isr_t handler;   /* ISR function pointer (NULL if unused) */
    void            *context;   /* Opaque context passed to the handler  */
} isr_entry_t;

static isr_entry_t s_isr_table[ESP32C6_CPU_INTR_LINE_COUNT];

/* Track which CPU lines use edge-triggered interrupts (bit per line). */
static uint32_t s_edge_mask;

/* Next available CPU interrupt line for automatic allocation.
   Lines 0 is reserved (not usable per ESP32-C6 TRM). */
static unsigned s_next_cpu_line = 1;


/* --------------------------------------------------------------------------
 *  esp32c6_interrupt_init
 *
 *  Initialize the PLIC to a known-safe state.  Called once during startup
 *  before any interrupts are enabled.
 * -------------------------------------------------------------------------- */

void esp32c6_interrupt_init(void)
{
    unsigned i;

    /* Disable all CPU interrupt lines. */
    REG_WRITE(PLIC_MXINT_ENABLE_REG, 0x00000000UL);

    /* All lines level-triggered initially. */
    REG_WRITE(PLIC_MXINT_TYPE_REG, 0x00000000UL);

    /* Clear any pending edge interrupts. */
    REG_WRITE(PLIC_MXINT_CLEAR_REG, 0xFFFFFFFFUL);

    /* Set all priorities to 0 (disabled). */
    for (i = 0; i < ESP32C6_CPU_INTR_LINE_COUNT; i++)
    {
        REG_WRITE(PLIC_MXINT_PRI_REG(i), 0);
        s_isr_table[i].handler = (c6_example_isr_t)0;
        s_isr_table[i].context = (void *)0;
    }

    /* Set threshold to 0: accept any priority > 0. */
    REG_WRITE(PLIC_MXINT_THRESH_REG, 0);

    s_edge_mask     = 0;
    s_next_cpu_line = 1;

    /* Enable Machine External Interrupts in mie CSR (bit 11). */
    __asm__ volatile("csrs mie, %0" :: "r"(1UL << 11) : "memory");
}


/* --------------------------------------------------------------------------
 *  c6_example_interrupt_attach
 *
 *  Register an ISR handler for a peripheral interrupt source.
 *  Automatically allocates the next available CPU interrupt line,
 *  configures the Interrupt Matrix routing, sets priority and trigger
 *  type, and enables the line in the PLIC.
 *
 *  Parameters:
 *    source   - Peripheral interrupt source index (from interrupts.h enum)
 *    priority - PLIC priority (1-15, higher = more urgent)
 *    handler  - C function to call when the interrupt fires
 *    context  - Opaque pointer passed to handler
 *
 *  Returns the allocated CPU interrupt line, or -1 on failure.
 * -------------------------------------------------------------------------- */

int c6_example_interrupt_attach(unsigned source, unsigned priority,
                                c6_example_isr_t handler, void *context)
{
    unsigned cpu_line;

    if (handler == (c6_example_isr_t)0)
    {
        return -1;
    }

    if (s_next_cpu_line >= ESP32C6_CPU_INTR_LINE_COUNT)
    {
        return -1;   /* All CPU interrupt lines are allocated. */
    }

    cpu_line = s_next_cpu_line++;

    /* Store handler in the dispatch table. */
    s_isr_table[cpu_line].handler = handler;
    s_isr_table[cpu_line].context = context;

    /* Route peripheral source to CPU interrupt line via Interrupt Matrix. */
    REG_WRITE(INT_MATRIX_MAP_REG(source), cpu_line);

    /* Set priority (must be > 0 for the interrupt to be serviced). */
    if (priority == 0)
    {
        priority = 1;
    }
    REG_WRITE(PLIC_MXINT_PRI_REG(cpu_line), priority);

    /* All peripheral interrupt sources on ESP32-C6 (including SYSTIMER per
       soc_caps.h SOC_SYSTIMER_INT_LEVEL=1) use level-triggered interrupts.
       Clear the TYPE bit to 0 for level-triggered mode. */
    REG_CLR_BIT(PLIC_MXINT_TYPE_REG, (1UL << cpu_line));

    /* Enable the CPU interrupt line. */
    REG_SET_BIT(PLIC_MXINT_ENABLE_REG, (1UL << cpu_line));

    return (int)cpu_line;
}


/* --------------------------------------------------------------------------
 *  c6_example_interrupt_enable / _disable
 * -------------------------------------------------------------------------- */

void c6_example_interrupt_enable(unsigned cpu_line)
{
    if (cpu_line < ESP32C6_CPU_INTR_LINE_COUNT)
    {
        REG_SET_BIT(PLIC_MXINT_ENABLE_REG, (1UL << cpu_line));
    }
}

void c6_example_interrupt_disable(unsigned cpu_line)
{
    if (cpu_line < ESP32C6_CPU_INTR_LINE_COUNT)
    {
        REG_CLR_BIT(PLIC_MXINT_ENABLE_REG, (1UL << cpu_line));
    }
}


/* --------------------------------------------------------------------------
 *  esp32c6_interrupt_dispatch
 *
 *  Called from assembly (vectors.S) on the ThreadX system stack after
 *  _tx_thread_context_save has completed.  Reads the PLIC claim register
 *  to identify the highest-priority pending interrupt line, dispatches
 *  the registered handler, and clears edge-triggered interrupts.
 *
 *  This function must NOT be called directly from application code.
 * -------------------------------------------------------------------------- */

void esp32c6_interrupt_dispatch(void)
{
    uint32_t cpu_line;

    /* Read the PLIC claim register to get the highest-priority pending line. */
    cpu_line = REG_READ(PLIC_MXINT_CLAIM_REG);

    /* On Espressif RISC-V cores, mcause bits [4:0] directly encode the CPU interrupt line.
       If the PLIC claim register reads 0, fall back to reading mcause. */
    if (cpu_line == 0)
    {
        uint32_t mcause;
        __asm__ volatile("csrr %0, mcause" : "=r"(mcause));
        cpu_line = mcause & 0x1FUL;
    }

    if (cpu_line > 0 && cpu_line < ESP32C6_CPU_INTR_LINE_COUNT)
    {
        /* Dispatch to the registered handler. */
        if (s_isr_table[cpu_line].handler != (c6_example_isr_t)0)
        {
            s_isr_table[cpu_line].handler(s_isr_table[cpu_line].context);
        }

        /* Clear edge-triggered interrupts in the PLIC if applicable. */
        if (s_edge_mask & (1UL << cpu_line))
        {
            REG_WRITE(PLIC_MXINT_CLEAR_REG, (1UL << cpu_line));
        }
    }
}
