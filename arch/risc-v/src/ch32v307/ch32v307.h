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
 * arch/risc-v/src/ch32v307/ch32v307.h
 *
 * Main header for CH32V307 chip-level support.
 * Includes all hardware register definitions and provides common
 * register access macros and IRQ definitions.
 ****************************************************************************/

#ifndef __ARCH_RISCV_SRC_CH32V307_CH32V307_H
#define __ARCH_RISCV_SRC_CH32V307_CH32V307_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

#include "hardware/ch32v307_memorymap.h"
#include "hardware/ch32v307_rcc.h"
#include "hardware/ch32v307_uart.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Register access macros */

#define getreg32(a)       (*(volatile uint32_t *)(a))
#define putreg32(v, a)    (*(volatile uint32_t *)(a) = (v))
#define modifyreg32(a, clearbits, setbits) \
  putreg32((getreg32(a) & ~(clearbits)) | (setbits), (a))

#define getreg16(a)       (*(volatile uint16_t *)(a))
#define putreg16(v, a)    (*(volatile uint16_t *)(a) = (v))

#define getreg8(a)        (*(volatile uint8_t *)(a))
#define putreg8(v, a)     (*(volatile uint8_t *)(a) = (v))

/****************************************************************************
 * IRQ Definitions
 *
 * CH32V307 PFIC vector layout:
 *   0:  Reset
 *   1:  Reserved
 *   2:  NMI
 *   3:  HardFault
 *   4:  Reserved
 *   5:  Ecall M-mode
 *   6-11: Reserved
 *   12: SysTick
 *   13: Reserved
 *   14: Software interrupt
 *   15: Reserved
 *   16+: External peripheral IRQs
 *
 * NuttX convention: IRQ numbers start at 0.
 * We map PFIC vector numbers directly.
 ****************************************************************************/

/* Core exception IRQs */


/* External peripheral IRQs (vector = 16 + n) */



/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifndef __ASSEMBLY__

/* Clock initialization — sets up HSE, PLL, flash wait states */

void ch32v307_clockconfig(void);

/* Low-level UART for early boot console */

void ch32v307_lowsetup(void);

/* GPIO configuration */

void ch32v307_gpio_config(uint32_t port_base, uint32_t pin,
                          uint32_t mode, uint32_t cnf);

/* PFIC interrupt controller */

void ch32v307_pfic_enable_irq(int irq);
void ch32v307_pfic_disable_irq(int irq);
void ch32v307_pfic_set_priority(int irq, uint8_t priority);
void ch32v307_pfic_clear_pending(int irq);

/* Board-level initialization (implemented in board src/) */

void ch32v307_board_initialize(void);

#ifdef CONFIG_BOARDCTL
int board_app_initialize(uintptr_t arg);
#endif

#endif /* __ASSEMBLY__ */
#endif /* __ARCH_RISCV_SRC_CH32V307_CH32V307_H */
