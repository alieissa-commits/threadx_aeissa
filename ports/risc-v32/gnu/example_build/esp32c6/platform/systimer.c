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
/*  ESP32-C6 SYSTIMER Driver (ThreadX Kernel Tick)                        */
/*                                                                        */
/*  Configures hardware SYSTIMER Target 0 for 100 Hz periodic interrupts   */
/*  using Unit 0 52-bit counter running at 16 MHz.                        */
/*                                                                        */
/*  Register offsets & bit fields verified against ESP-IDF v6.0.1:         */
/*    components/soc/esp32c6/register/soc/systimer_reg.h                  */
/*                                                                        */
/**************************************************************************/

#include "../include/esp32c6_example.h"
#include "tx_api.h"

/* Declaration of ThreadX port timer interrupt function */
extern void _tx_timer_interrupt(void);


/* --------------------------------------------------------------------------
 *  systimer_isr
 *
 *  ISR handler registered with the platform interrupt dispatcher.
 *  Clears the SYSTIMER Target 0 interrupt flag and calls ThreadX kernel
 *  timer processing routine.
 * -------------------------------------------------------------------------- */

static void systimer_isr(void *context)
{
    (void)context;

    /* Clear Target 0 interrupt status bit */
    REG_WRITE(SYSTIMER_INT_CLR_REG, SYSTIMER_TARGET0_INT_BIT);

    /* Process ThreadX kernel tick (system clock increment, time slice, timers) */
    _tx_timer_interrupt();
}


/* --------------------------------------------------------------------------
 *  esp32c6_systimer_init
 *
 *  Initialize hardware SYSTIMER Unit 0 and Target 0 comparator for 100 Hz
 *  periodic interrupts, then register the ISR with the interrupt dispatcher.
 * -------------------------------------------------------------------------- */

void esp32c6_systimer_init(void)
{
    uint32_t period_ticks;

    /* Step 0: Enable SYSTIMER Peripheral Clocks via PCR.
       Without these, all SYSTIMER register writes are ignored. */
    REG_SET_BIT(PCR_SYSTIMER_CONF_REG, PCR_SYSTIMER_CLK_EN);
    REG_SET_BIT(PCR_SYSTIMER_FUNC_CLK_CONF_REG, PCR_SYSTIMER_FUNC_CLK_EN);

    /* Step 1: Enable SYSTIMER register clock gate and Unit 0 counter.
       Do NOT enable the Target 0 alarm yet (bit 24) — must come last. */
    REG_SET_BIT(SYSTIMER_CONF_REG, SYSTIMER_CLK_EN | SYSTIMER_TIMER_UNIT0_WORK_EN);

    /* Step 2: Reset Unit 0 counter to 0 so the period comparator fires
       at predictable intervals from boot.  Write 0 to load registers,
       then pulse UNIT0_LOAD to latch the value. */
    REG_WRITE(SYSTIMER_UNIT0_LOAD_HI_REG, 0);
    REG_WRITE(SYSTIMER_UNIT0_LOAD_LO_REG, 0);
    REG_WRITE(SYSTIMER_UNIT0_LOAD_REG, SYSTIMER_TIMER_UNIT0_LOAD); /* latch */

    /* Step 3: Calculate period ticks for the configured ThreadX tick rate.
       SYSTIMER Unit 0 runs at 16 MHz (40 MHz XTAL / 2.5 fixed divider).
       At 100 Hz: 16,000,000 / 100 = 160,000 ticks per tick period.       */
    period_ticks = ESP32C6_SYSTIMER_CLK_FREQ_HZ / TX_TIMER_TICKS_PER_SECOND;

    /* Step 4: Disable alarm, configure periodic mode + period, then apply.
       This is the exact sequence used by the ESP-IDF systimer HAL
       (systimer_hal_set_alarm_period → disable → set → apply → enable).  */
    REG_CLR_BIT(SYSTIMER_CONF_REG, SYSTIMER_TARGET0_WORK_EN); /* Disable Target 0 alarm */
    REG_WRITE(SYSTIMER_TARGET0_CONF_REG,                      /* Periodic mode + period   */
              SYSTIMER_TARGET0_PERIOD_MODE |
              (period_ticks & SYSTIMER_TARGET0_PERIOD_MASK));
    REG_WRITE(SYSTIMER_COMP0_LOAD_REG, SYSTIMER_TIMER_COMP0_LOAD); /* latch config */
    REG_SET_BIT(SYSTIMER_CONF_REG, SYSTIMER_TARGET0_WORK_EN); /* Enable Target 0 alarm  */

    /* Step 5: Enable Target 0 interrupt in SYSTIMER. */
    REG_SET_BIT(SYSTIMER_INT_ENA_REG, SYSTIMER_TARGET0_INT_BIT);

    /* Step 6: Route SYSTIMER Target 0 through the Interrupt Matrix to the
       PLIC and register our ISR handler. */
    c6_example_interrupt_attach(ESP32C6_ETS_SYSTIMER_TARGET0_INTR_SOURCE,
                                1,            /* Priority 1 */
                                systimer_isr, /* ISR callback */
                                (void *)0);   /* Context */
}
