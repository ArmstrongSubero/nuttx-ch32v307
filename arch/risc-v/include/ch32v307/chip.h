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
 * arch/risc-v/include/ch32v307/chip.h
 *
 * CH32V307 chip feature definitions
 ****************************************************************************/

#ifndef __ARCH_RISCV_INCLUDE_CH32V307_CHIP_H
#define __ARCH_RISCV_INCLUDE_CH32V307_CHIP_H

#define CH32V307_NUSART       8   /* USART1-3, UART4-8 */
#define CH32V307_NSPI         3   /* SPI1-3 */
#define CH32V307_NI2C         2   /* I2C1-2 */
#define CH32V307_NCAN         2   /* CAN1-2 */
#define CH32V307_NADC         2   /* ADC1-2, 16 channels */
#define CH32V307_NDAC         2   /* DAC1-2 */
#define CH32V307_NTIMERS      10  /* TIM1-10 */
#define CH32V307_NGPIO_PORTS  5   /* GPIOA-E */
#define CH32V307_NDMA         2   /* DMA1 (7ch), DMA2 (11ch) */

/* RISC-V Core: QingKe V4F — rv32imacf */

#define CH32V307_HAVE_FPU     1   /* Single-precision FPU */
#define CH32V307_HAVE_MUL     1   /* Hardware multiply (single-cycle) */
#define CH32V307_HAVE_DIV     1   /* Hardware divide */
#define CH32V307_HAVE_ATOMIC  1   /* Atomic instructions */
#define CH32V307_HAVE_COMPRESSED 1 /* Compressed instructions */

/* System clock: default 144MHz via PLL from 8MHz HSE */

#define CH32V307_HSI_FREQ     8000000   /* Internal RC oscillator */
#define CH32V307_HSE_FREQ     8000000   /* External crystal on EVT-R1 */
#define CH32V307_SYSCLK_FREQ  144000000 /* Default PLL output */
#define CH32V307_HCLK_FREQ    144000000 /* AHB clock */
#define CH32V307_PCLK1_FREQ   72000000  /* APB1 clock (max 72MHz) */
#define CH32V307_PCLK2_FREQ   144000000 /* APB2 clock */

#endif /* __ARCH_RISCV_INCLUDE_CH32V307_CHIP_H */
