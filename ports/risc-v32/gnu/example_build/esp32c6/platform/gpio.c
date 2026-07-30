/***************************************************************************
 * Copyright (c) 2026 Eclipse ThreadX contributors
 *
 * This program and the accompanying materials are made available under the
 * terms of the MIT License which is available at
 * https://opensource.org/licenses/MIT.
 *
 * SPDX-License-Identifier: MIT
 **************************************************************************/

#include "../include/esp32c6_example.h"

/* GPIO Register Offsets */
#define GPIO_OUT_REG                    (ESP32C6_GPIO_BASE + 0x0004)
#define GPIO_OUT_W1TS_REG               (ESP32C6_GPIO_BASE + 0x0008)
#define GPIO_OUT_W1TC_REG               (ESP32C6_GPIO_BASE + 0x000C)
#define GPIO_ENABLE_REG                 (ESP32C6_GPIO_BASE + 0x0020)

#define ESP32C6_LED_GPIO_PIN            8  /* Onboard LED on ESP32-C6-DevKitC-1 */

static bool s_led_state = false;

void esp32c6_gpio_init(void)
{
    /* Enable GPIO 8 as output pin */
    REG_SET_BIT(GPIO_ENABLE_REG, (1UL << ESP32C6_LED_GPIO_PIN));
}

void esp32c6_gpio_toggle_led(void)
{
    s_led_state = !s_led_state;

    if (s_led_state)
    {
        /* Set GPIO 8 output HIGH */
        REG_WRITE(GPIO_OUT_W1TS_REG, (1UL << ESP32C6_LED_GPIO_PIN));
    }
    else
    {
        /* Set GPIO 8 output LOW */
        REG_WRITE(GPIO_OUT_W1TC_REG, (1UL << ESP32C6_LED_GPIO_PIN));
    }
}
