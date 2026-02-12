/*
 * Copyright (c) 2013-2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2017,2019,2022,2023 NXP
 *
 * Redistribution and use in source and binary forms, with or without
 modification,
 * are permitted provided that the following conditions are met:
 *
 * o Redistributions of source code must retain the above copyright notice, this
 list
 *   of conditions and the following disclaimer.
 *
 * o Redistributions in binary form must reproduce the above copyright notice,
 this
 *   list of conditions and the following disclaimer in the documentation and/or
 *   other materials provided with the distribution.

 * o Neither the name of Freescale Semiconductor, Inc. nor the names of its
 *   contributors may be used to endorse or promote products derived from this
 *   software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef __GPIO_PINS_H__
#define __GPIO_PINS_H__

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/kernel.h>

/*! @file */
/*!*/
/*! This file contains gpio pin definitions used by gpio peripheral driver.*/
/*! The enums in _gpio_pins map to the real gpio pin numbers defined in*/
/*! gpioPinLookupTable. And this might be different in different board.*/

/***********************************************************************************************
 **	Global macros and definitions
 ***********************************************************************************************/
#define PN7160_NODE DT_NODELABEL(pn7160)
static const struct i2c_dt_spec pn7160_i2c = I2C_DT_SPEC_GET(PN7160_NODE);

static const struct gpio_dt_spec pn7160_reset =
    GPIO_DT_SPEC_GET(PN7160_NODE, enable_gpios);
static const struct gpio_dt_spec pn7160_irq =
    GPIO_DT_SPEC_GET(PN7160_NODE, irq_gpios);

#define VO_LED_NODE DT_ALIAS(voleden)
// const struct gpio_dt_spec PORT_VO_LED_EN = GPIO_DT_SPEC_GET(VO_LED_NODE,
// gpios);

#define LED0_NODE DT_ALIAS(led0)

#define CONFIG_ENABLE_DRIVER_CRP 1
#define CONFIG_CRP_SETTING_NO_CRP 1

/* definitions for i2c link */
#define DEFAULT_I2C I2C0
#define CONFIG_ENABLE_DRIVER_I2C 1
#define CONFIG_I2C_DEFAULT_I2C_IRQHANDLER 1

/* definitions for SPI link */
#define CONFIG_ENABLE_DRIVER_SSP 1

/* definitions for GPIO */
#define CONFIG_ENABLE_DRIVER_GPIO 1

/* definitions for UART */
#define CONFIG_ENABLE_DRIVER_UART 1
#define CONFIG_UART_DEFAULT_UART_IRQHANDLER 1
#define CONFIG_UART_ENABLE_INTERRUPT 1
#define CONFIG_UART_ENABLE_TX_INTERRUPT 1

#define CONFIG_ENABLE_DRIVER_PRINTF 1

#define BOARD_NXPNCI_I2C_ADDR 0x28U

#define PORT0 0
#define PORT1 1

/* P1.10 and P1.08 worked  on nrf52840-dk */
/* P0.04 and P1.08 didn't work */
#define PORT_IRQ PORT0
#define PORT_VEN PORT1
#define PIN_IRQ 4  // P0.6 <- P1.010
#define PIN_VEN 8  // P0.7 <- P1.08

#define SET_OUT 1
#define SET_IN 0

#define HIGH 1
#define LOW 0

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* As per datasheet, taking to maximum 8Mhz of QN9090 */
#define UWB_SPI_BAUDRATE (8 * 1000 * 1000U)  // 8 MHz
#define HBCI_HEADER_SIZE 4
/* SPI */
#define UWB_SPI_NODE DT_ALIAS(uwbspi)

#define UWB_SPI_SSEL 0
#define ACCEL_SPI_SSEL 1

/* * [Zephyr GPIO Wrapper]
 * 定義一個結構來相容舊程式碼的 gpioInputPinConfig_t
 * 核心是包含 Zephyr 的 gpio_dt_spec。
 */
typedef struct {
  struct gpio_dt_spec spec;
  const char* label; /* 用於除錯或 Log */
} zephyr_pin_config_t;

/* 將舊型別映射到我們的新結構 */
typedef zephyr_pin_config_t gpioInputPinConfig_t;
typedef zephyr_pin_config_t gpioOutputPinConfig_t;

extern const gpioInputPinConfig_t dk6_button_io_pins[];
extern const gpioOutputPinConfig_t dk6_leds_io_pins[];

#define ledPins dk6_leds_io_pins
#define switchPins dk6_button_io_pins

#endif /* __GPIO_PINS_H__ */
