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
/*  ESP32-C6 Minimal Example Platform Header                              */
/*                                                                        */
/*  Hardware register definitions verified against ESP-IDF v6.0.1:        */
/*    components/soc/esp32c6/register/soc/reg_base.h                      */
/*    components/soc/esp32c6/register/soc/systimer_reg.h                  */
/*    components/soc/esp32c6/register/soc/intpri_reg.h                    */
/*    components/soc/esp32c6/register/soc/interrupt_matrix_reg.h          */
/*    components/soc/esp32c6/include/soc/interrupts.h                     */
/*                                                                        */
/**************************************************************************/

#ifndef ESP32C6_EXAMPLE_H
#define ESP32C6_EXAMPLE_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif


/* --------------------------------------------------------------------------
 *  System Clock Frequencies
 * -------------------------------------------------------------------------- */

#define ESP32C6_CPU_CLK_FREQ_HZ         160000000UL     /* 160 MHz HP CPU              */
#define ESP32C6_SYSTIMER_CLK_FREQ_HZ    16000000UL      /* 16 MHz SYSTIMER (XTAL/2.5)  */

#ifndef TX_TIMER_TICKS_PER_SECOND
#define TX_TIMER_TICKS_PER_SECOND       100UL           /* 100 Hz ThreadX Kernel Tick  */
#endif


/* --------------------------------------------------------------------------
 *  Physical Memory Base Addresses
 *  Source: ESP-IDF v6.0.1 components/soc/esp32c6/register/soc/reg_base.h
 * -------------------------------------------------------------------------- */

#define ESP32C6_INTPRI_BASE             0x600C5000UL    /* DR_REG_INTPRI_BASE          */
#define ESP32C6_PLIC_BASE               ESP32C6_INTPRI_BASE
#define ESP32C6_UART0_BASE              0x60000000UL    /* DR_REG_UART_BASE            */
#define ESP32C6_SYSTIMER_BASE           0x6000A000UL    /* DR_REG_SYSTIMER_BASE        */
#define ESP32C6_USB_SERIAL_JTAG_BASE    0x6000F000UL    /* DR_REG_USB_SERIAL_JTAG_BASE */
#define ESP32C6_INT_MATRIX_BASE         0x60010000UL    /* DR_REG_INTMTX_BASE          */
#define ESP32C6_GPIO_BASE               0x60091000UL    /* DR_REG_GPIO_BASE            */
#define ESP32C6_PCR_BASE                0x60096000UL    /* DR_REG_PCR_BASE             */
#define ESP32C6_LP_AON_BASE             0x600B1000UL    /* DR_REG_LP_AON_BASE          */
#define ESP32C6_LP_WDT_BASE             0x600B1C00UL    /* DR_REG_LP_WDT_BASE          */

/* PCR Clock Control Registers */
#define PCR_UART0_CONF_REG              (ESP32C6_PCR_BASE + 0x0000)
#define PCR_SYSTIMER_CONF_REG           (ESP32C6_PCR_BASE + 0x0054)
#define PCR_SYSTIMER_FUNC_CLK_CONF_REG  (ESP32C6_PCR_BASE + 0x0058)
#define PCR_USB_DEVICE_CONF_REG         (ESP32C6_PCR_BASE + 0x008C)

#define PCR_SYSTIMER_CLK_EN             (1UL << 0)
#define PCR_SYSTIMER_FUNC_CLK_EN        (1UL << 22)


/* --------------------------------------------------------------------------
 *  Register Access Macros
 *  Uses uintptr_t for clean 32-bit pointer casts.
 * -------------------------------------------------------------------------- */

#define REG_READ(addr)          (*(volatile uint32_t *)(uintptr_t)(addr))
#define REG_WRITE(addr, val)    (*(volatile uint32_t *)(uintptr_t)(addr) = (uint32_t)(val))
#define REG_SET_BIT(addr, bit)  (*(volatile uint32_t *)(uintptr_t)(addr) |= (uint32_t)(bit))
#define REG_CLR_BIT(addr, bit)  (*(volatile uint32_t *)(uintptr_t)(addr) &= ~(uint32_t)(bit))


/* --------------------------------------------------------------------------
 *  INTPRI (CPU Interrupt Controller) Registers
 *  Source: ESP-IDF v6.0.1 components/soc/esp32c6/register/soc/intpri_reg.h
 * -------------------------------------------------------------------------- */

#define PLIC_MXINT_ENABLE_REG           (ESP32C6_INTPRI_BASE + 0x0000)  /* INTPRI_CORE0_CPU_INT_ENABLE_REG */
#define PLIC_MXINT_TYPE_REG             (ESP32C6_INTPRI_BASE + 0x0004)  /* INTPRI_CORE0_CPU_INT_TYPE_REG   */
#define PLIC_MXINT_CLEAR_REG            (ESP32C6_INTPRI_BASE + 0x0008)  /* INTPRI_CORE0_CPU_INT_CLEAR_REG  */
#define PLIC_MXINT_PRI_REG(n)           (ESP32C6_INTPRI_BASE + 0x000C + ((n) * 4)) /* INTPRI_CORE0_CPU_INT_PRI_N */
#define PLIC_MXINT_THRESH_REG           (ESP32C6_INTPRI_BASE + 0x008C)  /* INTPRI_CORE0_CPU_INT_THRESH_REG */
#define PLIC_MXINT_CLAIM_REG            (ESP32C6_INTPRI_BASE + 0x0008)  /* INTPRI_CORE0_CPU_INT_EIP_STATUS */

#define ESP32C6_CPU_INTR_LINE_COUNT     32


/* --------------------------------------------------------------------------
 *  Interrupt Matrix
 *  Source: ESP-IDF v6.0.1 components/soc/esp32c6/register/soc/interrupt_matrix_reg.h
 *
 *  Each peripheral source has a 4-byte mapping register.
 *  Writing a CPU interrupt line number (0-31) routes that peripheral's
 *  interrupt to the specified CPU line.
 * -------------------------------------------------------------------------- */

#define INT_MATRIX_MAP_REG(source)      (ESP32C6_INT_MATRIX_BASE + ((source) * 4))


/* --------------------------------------------------------------------------
 *  USB Serial/JTAG Registers
 *  Source: ESP-IDF v6.0.1 components/soc/esp32c6/register/soc/usb_serial_jtag_reg.h
 * -------------------------------------------------------------------------- */

#define USB_SERIAL_JTAG_EP1_REG         (ESP32C6_USB_SERIAL_JTAG_BASE + 0x00)
#define USB_SERIAL_JTAG_EP1_CONF_REG    (ESP32C6_USB_SERIAL_JTAG_BASE + 0x04)


/* --------------------------------------------------------------------------
 *  SYSTIMER Registers
 *  Source: ESP-IDF v6.0.1 components/soc/esp32c6/register/soc/systimer_reg.h
 * -------------------------------------------------------------------------- */

/* Configuration and control */
#define SYSTIMER_CONF_REG               (ESP32C6_SYSTIMER_BASE + 0x0000)
#define SYSTIMER_UNIT0_OP_REG           (ESP32C6_SYSTIMER_BASE + 0x0004)

/* Unit 0 load value (for resetting the counter) */
#define SYSTIMER_UNIT0_LOAD_HI_REG     (ESP32C6_SYSTIMER_BASE + 0x000C)
#define SYSTIMER_UNIT0_LOAD_LO_REG     (ESP32C6_SYSTIMER_BASE + 0x0010)

/* Target 0 comparison value (one-shot mode) */
#define SYSTIMER_TARGET0_HI_REG         (ESP32C6_SYSTIMER_BASE + 0x001C)
#define SYSTIMER_TARGET0_LO_REG         (ESP32C6_SYSTIMER_BASE + 0x0020)

/* Target 0 configuration (periodic mode period + enable bits) */
#define SYSTIMER_TARGET0_CONF_REG       (ESP32C6_SYSTIMER_BASE + 0x0034)

/* Apply / load registers */
#define SYSTIMER_COMP0_LOAD_REG         (ESP32C6_SYSTIMER_BASE + 0x0050)
#define SYSTIMER_UNIT0_LOAD_REG         (ESP32C6_SYSTIMER_BASE + 0x005C)

/* Interrupt registers */
#define SYSTIMER_INT_ENA_REG            (ESP32C6_SYSTIMER_BASE + 0x0064)
#define SYSTIMER_INT_RAW_REG            (ESP32C6_SYSTIMER_BASE + 0x0068)
#define SYSTIMER_INT_CLR_REG            (ESP32C6_SYSTIMER_BASE + 0x006C)
#define SYSTIMER_INT_ST_REG             (ESP32C6_SYSTIMER_BASE + 0x0070)

/* SYSTIMER_CONF_REG bit fields */
#define SYSTIMER_CLK_EN                 (1UL << 31)     /* Clock gate enable           */
#define SYSTIMER_TIMER_UNIT0_WORK_EN    (1UL << 30)     /* Unit 0 counter enable       */
#define SYSTIMER_TARGET0_WORK_EN        (1UL << 24)     /* Target 0 alarm enable       */

/* SYSTIMER_TARGET0_CONF_REG bit fields */
#define SYSTIMER_TARGET0_TIMER_UNIT_SEL (1UL << 31)     /* 0=Unit0, 1=Unit1            */
#define SYSTIMER_TARGET0_PERIOD_MODE    (1UL << 30)     /* 0=one-shot, 1=periodic      */
#define SYSTIMER_TARGET0_PERIOD_MASK    0x03FFFFFFUL    /* Bits [25:0]: period ticks   */

/* SYSTIMER_COMP0_LOAD_REG bit fields */
#define SYSTIMER_TIMER_COMP0_LOAD       (1UL << 0)      /* Apply comparator config     */

/* SYSTIMER_UNIT0_LOAD_REG bit fields */
#define SYSTIMER_TIMER_UNIT0_LOAD       (1UL << 0)      /* Apply counter load value    */

/* Interrupt bit positions (same for ENA, RAW, CLR, ST registers) */
#define SYSTIMER_TARGET0_INT_BIT        (1UL << 0)
#define SYSTIMER_TARGET1_INT_BIT        (1UL << 1)
#define SYSTIMER_TARGET2_INT_BIT        (1UL << 2)


/* --------------------------------------------------------------------------
 *  Hardware Peripheral Interrupt Source Indices
 *
 *  Zero-based enum values from:
 *    ESP-IDF v6.0.1  components/soc/esp32c6/include/soc/interrupts.h
 *
 *  These source IDs are written to INT_MATRIX_MAP_REG(source) to route a
 *  peripheral interrupt to a chosen CPU interrupt line (0-31).
 *
 *  IMPORTANT: These values are ESP32-C6 specific and must be re-verified
 *  whenever the pinned ESP-IDF revision changes.  Do NOT copy them from
 *  other ESP32 variants — the enumeration differs between chips.
 * -------------------------------------------------------------------------- */

/* GPIO -------------------------------------------------------------------- */
#define ESP32C6_ETS_GPIO_INTR_SOURCE                30  /* ETS_GPIO_INTR_SOURCE           */
#define ESP32C6_ETS_GPIO_NMI_INTR_SOURCE            31  /* ETS_GPIO_NMI_SOURCE            */

/* UART -------------------------------------------------------------------- */
#define ESP32C6_ETS_UART0_INTR_SOURCE               43  /* ETS_UART0_INTR_SOURCE          */
#define ESP32C6_ETS_UART1_INTR_SOURCE               44  /* ETS_UART1_INTR_SOURCE          */

/* USB Serial/JTAG --------------------------------------------------------- */
#define ESP32C6_ETS_USB_SERIAL_JTAG_INTR_SOURCE     48  /* ETS_USB_SERIAL_JTAG_INTR_SOURCE */

/* Timer Group 0 ----------------------------------------------------------- */
#define ESP32C6_ETS_TG0_T0_INTR_SOURCE             51  /* ETS_TG0_T0_LEVEL_INTR_SOURCE   */
#define ESP32C6_ETS_TG0_WDT_INTR_SOURCE            53  /* ETS_TG0_WDT_LEVEL_INTR_SOURCE  */

/* Timer Group 1 ----------------------------------------------------------- */
#define ESP32C6_ETS_TG1_T0_INTR_SOURCE             54  /* ETS_TG1_T0_LEVEL_INTR_SOURCE   */
#define ESP32C6_ETS_TG1_WDT_INTR_SOURCE            56  /* ETS_TG1_WDT_LEVEL_INTR_SOURCE  */

/* SYSTIMER (kernel tick + high-resolution timer) -------------------------- */
#define ESP32C6_ETS_SYSTIMER_TARGET0_INTR_SOURCE    57  /* ETS_SYSTIMER_TARGET0_INTR_SOURCE */
#define ESP32C6_ETS_SYSTIMER_TARGET1_INTR_SOURCE    58  /* ETS_SYSTIMER_TARGET1_INTR_SOURCE */
#define ESP32C6_ETS_SYSTIMER_TARGET2_INTR_SOURCE    59  /* ETS_SYSTIMER_TARGET2_INTR_SOURCE */


/* --------------------------------------------------------------------------
 *  CPU Interrupt Line Assignments
 *
 *  These are the CPU interrupt lines (0-31) to which we route peripherals
 *  via the Interrupt Matrix.  Line 0 is reserved (not usable).
 * -------------------------------------------------------------------------- */

#define ESP32C6_CPU_INTR_SYSTIMER_TICK  1       /* CPU line 1: ThreadX tick     */
#define ESP32C6_CPU_INTR_GPIO           2       /* CPU line 2: GPIO demo        */


/* --------------------------------------------------------------------------
 *  ISR Dispatch API
 *
 *  Provides a small, example-local interrupt table for routing CPU
 *  interrupt lines to registered C handlers.  Follows the pattern
 *  specified in the integration plan Section 7.2.
 * -------------------------------------------------------------------------- */

typedef void (*c6_example_isr_t)(void *context);

int  c6_example_interrupt_attach(unsigned source, unsigned priority,
                                 c6_example_isr_t handler, void *context);
void c6_example_interrupt_enable(unsigned cpu_line);
void c6_example_interrupt_disable(unsigned cpu_line);


/* --------------------------------------------------------------------------
 *  Platform Function Declarations
 * -------------------------------------------------------------------------- */

/* Startup & trap handling */
void esp32c6_startup(void);
void esp32c6_trap_handler(uint32_t mcause, uint32_t mepc, uint32_t mtval);

/* Console output (via ESP32-C6 Mask ROM USB Serial/JTAG) */
void esp32c6_console_init(void);
void esp32c6_console_putc(char c);
void esp32c6_console_puts(const char *str);
void esp32c6_console_flush(void);
int esp32c6_printf(const char *fmt, ...);

/* Interrupt controller */
void esp32c6_interrupt_init(void);
void esp32c6_interrupt_dispatch(void);

/* SYSTIMER (ThreadX kernel tick) */
void esp32c6_systimer_init(void);

/* GPIO (onboard LED) */
void esp32c6_gpio_init(void);
void esp32c6_gpio_toggle_led(void);


#ifdef __cplusplus
}
#endif

#endif /* ESP32C6_EXAMPLE_H */
