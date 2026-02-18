/****************************************************************************
 * Copyright (c) 2025 Armstrong Subero
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/
/****************************************************************************
 * boards/risc-v/ch32v307/ch32v307-evt/include/board.h
 *
 * Board definitions for CH32V307V-EVT-R1.
 ****************************************************************************/

#ifndef __BOARDS_RISCV_CH32V307_CH32V307_EVT_INCLUDE_BOARD_H
#define __BOARDS_RISCV_CH32V307_CH32V307_EVT_INCLUDE_BOARD_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Clock configuration.
 * EVT-R1 has 8MHz HSE crystal.
 * PLL: HSE x18 = 144MHz SYSCLK.
 */

#define BOARD_HSE_FREQ          8000000
#define BOARD_SYSCLK_FREQ       144000000
#define BOARD_HCLK_FREQ         144000000   /* AHB  = SYSCLK / 1 */
#define BOARD_PCLK1_FREQ        72000000    /* APB1 = HCLK / 2 (max 72MHz) */
#define BOARD_PCLK2_FREQ        144000000   /* APB2 = HCLK / 1 */

/* Override chip-level defaults with board-specific values */

#define CH32V307_HSE_FREQ       BOARD_HSE_FREQ
#define CH32V307_SYSCLK_FREQ    BOARD_SYSCLK_FREQ
#define CH32V307_HCLK_FREQ      BOARD_HCLK_FREQ
#define CH32V307_PCLK1_FREQ     BOARD_PCLK1_FREQ
#define CH32V307_PCLK2_FREQ     BOARD_PCLK2_FREQ

/* LED definitions.
 * EVT-R1:
 *   LED1 = PE11 (active low)
 *   LED2 = PE12 (active low)
 */

#define BOARD_LED1_PORT         CH32V307_GPIOE_BASE
#define BOARD_LED1_PIN          11
#define BOARD_LED2_PORT         CH32V307_GPIOE_BASE
#define BOARD_LED2_PIN          12
#define BOARD_NLEDS             2

/* Button definitions.
 * EVT-R1:
 *   User button = PA0 (active low with external pull-up)
 */

#define BOARD_BUTTON_PORT       CH32V307_GPIOA_BASE
#define BOARD_BUTTON_PIN        0
#define BOARD_NBUTTONS          1

/* USART1 is the console, connected to WCH-Link serial.
 * TX = PA9, RX = PA10.
 * Directly accessible via USB-C on the WCH-Link side of the EVT board. */

#define BOARD_CONSOLE_UART      1
#define BOARD_CONSOLE_BAUD      115200

/* On-board WCH-Link debugger.
 * Connected via USB-C on the detachable left section of EVT-R1.
 * Uses RVSWD (2-wire proprietary debug), NOT standard JTAG.
 * Requires WCH's forked OpenOCD or wlink tool for flashing/debug.
 *
 * Flashing options:
 *   1. WCH OpenOCD + WCH-Link (RVSWD) — primary method
 *   2. wchisp (USB ISP) — hold BOOT0, reset, then flash via USB
 *   3. wlink (Rust tool) — alternative to OpenOCD
 *
 * To enter ISP mode on EVT-R1:
 *   Hold BOOT0 button -> press RESET -> release RESET -> release BOOT0
 */

/* Ethernet (10M with integrated PHY).
 * EVT-R1 has RJ45 connector.
 * RMII pins are fixed in hardware. */

/* USB.
 * EVT-R1 has two USB-C connectors:
 *   - USB HS (480Mbps) via built-in PHY
 *   - USB FS via OTG controller
 * These are separate peripherals with different register sets. */

#endif /* __BOARDS_RISCV_CH32V307_CH32V307_EVT_INCLUDE_BOARD_H */
