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
 * arch/risc-v/src/ch32v307/hardware/ch32v307_rcc.h
 *
 * RCC (Reset and Clock Control) for CH32V307.
 * Nearly identical to STM32F103/F2xx RCC — same register layout,
 * same PLL structure. Main difference: max SYSCLK is 144MHz.
 *
 * Clock tree:
 *   HSI (8MHz internal) or HSE (external crystal, typically 8MHz)
 *     -> PLL (x2..x18) -> SYSCLK (max 144MHz)
 *     -> AHB prescaler -> HCLK
 *       -> APB1 prescaler -> PCLK1 (max 72MHz)
 *       -> APB2 prescaler -> PCLK2 (max 144MHz)
 ****************************************************************************/

#ifndef __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_RCC_H
#define __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_RCC_H

#include "ch32v307_memorymap.h"

/****************************************************************************
 * Register Offsets
 ****************************************************************************/

#define CH32V307_RCC_CR           (CH32V307_RCC_BASE + 0x00)
#define CH32V307_RCC_CFGR0        (CH32V307_RCC_BASE + 0x04)
#define CH32V307_RCC_CIR          (CH32V307_RCC_BASE + 0x08)
#define CH32V307_RCC_APB2PRSTR    (CH32V307_RCC_BASE + 0x0C)
#define CH32V307_RCC_APB1PRSTR    (CH32V307_RCC_BASE + 0x10)
#define CH32V307_RCC_AHBPCENR     (CH32V307_RCC_BASE + 0x14)
#define CH32V307_RCC_APB2PCENR    (CH32V307_RCC_BASE + 0x18)
#define CH32V307_RCC_APB1PCENR    (CH32V307_RCC_BASE + 0x1C)
#define CH32V307_RCC_BDCTLR       (CH32V307_RCC_BASE + 0x20)
#define CH32V307_RCC_RSTSCKR      (CH32V307_RCC_BASE + 0x24)
#define CH32V307_RCC_AHBRSTR      (CH32V307_RCC_BASE + 0x28)
#define CH32V307_RCC_CFGR2        (CH32V307_RCC_BASE + 0x2C)

/****************************************************************************
 * RCC_CR — Clock Control Register
 ****************************************************************************/

#define RCC_CR_HSION              (1 << 0)
#define RCC_CR_HSIRDY             (1 << 1)
#define RCC_CR_HSITRIM_SHIFT      3
#define RCC_CR_HSITRIM_MASK       (0x1f << RCC_CR_HSITRIM_SHIFT)
#define RCC_CR_HSICAL_SHIFT       8
#define RCC_CR_HSICAL_MASK        (0xff << RCC_CR_HSICAL_SHIFT)
#define RCC_CR_HSEON              (1 << 16)
#define RCC_CR_HSERDY             (1 << 17)
#define RCC_CR_HSEBYP             (1 << 18)
#define RCC_CR_CSSON              (1 << 19)
#define RCC_CR_PLLON              (1 << 24)
#define RCC_CR_PLLRDY             (1 << 25)

/****************************************************************************
 * RCC_CFGR0 — Clock Configuration Register 0
 ****************************************************************************/

/* System clock switch (SW) */
#define RCC_CFGR0_SW_SHIFT        0
#define RCC_CFGR0_SW_MASK         (0x3 << RCC_CFGR0_SW_SHIFT)
#define RCC_CFGR0_SW_HSI          (0x0 << RCC_CFGR0_SW_SHIFT)
#define RCC_CFGR0_SW_HSE          (0x1 << RCC_CFGR0_SW_SHIFT)
#define RCC_CFGR0_SW_PLL          (0x2 << RCC_CFGR0_SW_SHIFT)

/* System clock switch status (SWS) */
#define RCC_CFGR0_SWS_SHIFT       2
#define RCC_CFGR0_SWS_MASK        (0x3 << RCC_CFGR0_SWS_SHIFT)
#define RCC_CFGR0_SWS_HSI         (0x0 << RCC_CFGR0_SWS_SHIFT)
#define RCC_CFGR0_SWS_HSE         (0x1 << RCC_CFGR0_SWS_SHIFT)
#define RCC_CFGR0_SWS_PLL         (0x2 << RCC_CFGR0_SWS_SHIFT)

/* AHB prescaler (HPRE) */
#define RCC_CFGR0_HPRE_SHIFT      4
#define RCC_CFGR0_HPRE_MASK       (0xf << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV1       (0x0 << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV2       (0x8 << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV4       (0x9 << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV8       (0xa << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV16      (0xb << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV64      (0xc << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV128     (0xd << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV256     (0xe << RCC_CFGR0_HPRE_SHIFT)
#define RCC_CFGR0_HPRE_DIV512     (0xf << RCC_CFGR0_HPRE_SHIFT)

/* APB1 prescaler (PPRE1) — max 72MHz */
#define RCC_CFGR0_PPRE1_SHIFT     8
#define RCC_CFGR0_PPRE1_MASK      (0x7 << RCC_CFGR0_PPRE1_SHIFT)
#define RCC_CFGR0_PPRE1_DIV1      (0x0 << RCC_CFGR0_PPRE1_SHIFT)
#define RCC_CFGR0_PPRE1_DIV2      (0x4 << RCC_CFGR0_PPRE1_SHIFT)
#define RCC_CFGR0_PPRE1_DIV4      (0x5 << RCC_CFGR0_PPRE1_SHIFT)
#define RCC_CFGR0_PPRE1_DIV8      (0x6 << RCC_CFGR0_PPRE1_SHIFT)
#define RCC_CFGR0_PPRE1_DIV16     (0x7 << RCC_CFGR0_PPRE1_SHIFT)

/* APB2 prescaler (PPRE2) — max 144MHz */
#define RCC_CFGR0_PPRE2_SHIFT     11
#define RCC_CFGR0_PPRE2_MASK      (0x7 << RCC_CFGR0_PPRE2_SHIFT)
#define RCC_CFGR0_PPRE2_DIV1      (0x0 << RCC_CFGR0_PPRE2_SHIFT)
#define RCC_CFGR0_PPRE2_DIV2      (0x4 << RCC_CFGR0_PPRE2_SHIFT)
#define RCC_CFGR0_PPRE2_DIV4      (0x5 << RCC_CFGR0_PPRE2_SHIFT)
#define RCC_CFGR0_PPRE2_DIV8      (0x6 << RCC_CFGR0_PPRE2_SHIFT)
#define RCC_CFGR0_PPRE2_DIV16     (0x7 << RCC_CFGR0_PPRE2_SHIFT)

/* ADC prescaler */
#define RCC_CFGR0_ADCPRE_SHIFT    14
#define RCC_CFGR0_ADCPRE_MASK     (0x3 << RCC_CFGR0_ADCPRE_SHIFT)
#define RCC_CFGR0_ADCPRE_DIV2     (0x0 << RCC_CFGR0_ADCPRE_SHIFT)
#define RCC_CFGR0_ADCPRE_DIV4     (0x1 << RCC_CFGR0_ADCPRE_SHIFT)
#define RCC_CFGR0_ADCPRE_DIV6     (0x2 << RCC_CFGR0_ADCPRE_SHIFT)
#define RCC_CFGR0_ADCPRE_DIV8     (0x3 << RCC_CFGR0_ADCPRE_SHIFT)

/* PLL source and multiplier */
#define RCC_CFGR0_PLLSRC          (1 << 16)   /* 0=HSI/2, 1=HSE (or HSE/PREDIV) */
#define RCC_CFGR0_PLLXTPRE        (1 << 17)   /* HSE divider for PLL: 0=HSE, 1=HSE/2 */

#define RCC_CFGR0_PLLMUL_SHIFT    18
#define RCC_CFGR0_PLLMUL_MASK     (0xf << RCC_CFGR0_PLLMUL_SHIFT)
#define RCC_CFGR0_PLLMUL(n)       (((n) - 2) << RCC_CFGR0_PLLMUL_SHIFT)  /* x2..x16 */
/* Extended multipliers via CFGR2 for x18 (144MHz from 8MHz HSE) */

/* MCO output */
#define RCC_CFGR0_MCO_SHIFT       24
#define RCC_CFGR0_MCO_MASK        (0xf << RCC_CFGR0_MCO_SHIFT)
#define RCC_CFGR0_MCO_NONE        (0x0 << RCC_CFGR0_MCO_SHIFT)
#define RCC_CFGR0_MCO_SYSCLK      (0x4 << RCC_CFGR0_MCO_SHIFT)
#define RCC_CFGR0_MCO_HSI         (0x5 << RCC_CFGR0_MCO_SHIFT)
#define RCC_CFGR0_MCO_HSE         (0x6 << RCC_CFGR0_MCO_SHIFT)
#define RCC_CFGR0_MCO_PLL         (0x7 << RCC_CFGR0_MCO_SHIFT)

/****************************************************************************
 * RCC_CFGR2 — Clock Configuration Register 2
 ****************************************************************************/

#define RCC_CFGR2_PREDIV1_SHIFT   0
#define RCC_CFGR2_PREDIV1_MASK    (0xf << RCC_CFGR2_PREDIV1_SHIFT)
#define RCC_CFGR2_PREDIV1(n)      (((n) - 1) << RCC_CFGR2_PREDIV1_SHIFT)  /* /1../16 */

/****************************************************************************
 * RCC_AHBPCENR — AHB Peripheral Clock Enable
 ****************************************************************************/

#define RCC_AHBPCENR_DMA1EN       (1 << 0)
#define RCC_AHBPCENR_DMA2EN       (1 << 1)
#define RCC_AHBPCENR_SRAMEN       (1 << 2)
#define RCC_AHBPCENR_FLITFEN      (1 << 4)
#define RCC_AHBPCENR_CRCEN        (1 << 6)
#define RCC_AHBPCENR_FSMCEN       (1 << 8)
#define RCC_AHBPCENR_RNGEN        (1 << 9)
#define RCC_AHBPCENR_SDIOEN       (1 << 10)
#define RCC_AHBPCENR_USBHSEN      (1 << 11)  /* USB HS clock */
#define RCC_AHBPCENR_OTGFSEN      (1 << 12)  /* USB OTG FS clock */
#define RCC_AHBPCENR_DVPEN        (1 << 13)
#define RCC_AHBPCENR_ETHMACEN     (1 << 14)
#define RCC_AHBPCENR_ETHMACTXEN   (1 << 15)
#define RCC_AHBPCENR_ETHMACRXEN   (1 << 16)

/****************************************************************************
 * RCC_APB2PCENR — APB2 Peripheral Clock Enable
 ****************************************************************************/

#define RCC_APB2PCENR_AFIOEN      (1 << 0)
#define RCC_APB2PCENR_IOPAEN      (1 << 2)
#define RCC_APB2PCENR_IOPBEN      (1 << 3)
#define RCC_APB2PCENR_IOPCEN      (1 << 4)
#define RCC_APB2PCENR_IOPDEN      (1 << 5)
#define RCC_APB2PCENR_IOPEEN      (1 << 6)
#define RCC_APB2PCENR_ADC1EN      (1 << 9)
#define RCC_APB2PCENR_ADC2EN      (1 << 10)
#define RCC_APB2PCENR_TIM1EN      (1 << 11)
#define RCC_APB2PCENR_SPI1EN      (1 << 12)
#define RCC_APB2PCENR_TIM8EN      (1 << 13)
#define RCC_APB2PCENR_USART1EN    (1 << 14)

/****************************************************************************
 * RCC_APB1PCENR — APB1 Peripheral Clock Enable
 ****************************************************************************/

#define RCC_APB1PCENR_TIM2EN      (1 << 0)
#define RCC_APB1PCENR_TIM3EN      (1 << 1)
#define RCC_APB1PCENR_TIM4EN      (1 << 2)
#define RCC_APB1PCENR_TIM5EN      (1 << 3)
#define RCC_APB1PCENR_TIM6EN      (1 << 4)
#define RCC_APB1PCENR_TIM7EN      (1 << 5)
#define RCC_APB1PCENR_WWDGEN      (1 << 11)
#define RCC_APB1PCENR_SPI2EN      (1 << 14)
#define RCC_APB1PCENR_SPI3EN      (1 << 15)
#define RCC_APB1PCENR_USART2EN    (1 << 17)
#define RCC_APB1PCENR_USART3EN    (1 << 18)
#define RCC_APB1PCENR_UART4EN     (1 << 19)
#define RCC_APB1PCENR_UART5EN     (1 << 20)
#define RCC_APB1PCENR_I2C1EN      (1 << 21)
#define RCC_APB1PCENR_I2C2EN      (1 << 22)
#define RCC_APB1PCENR_USBFSEN     (1 << 23)
#define RCC_APB1PCENR_CAN1EN      (1 << 25)
#define RCC_APB1PCENR_CAN2EN      (1 << 26)
#define RCC_APB1PCENR_BKPEN       (1 << 27)
#define RCC_APB1PCENR_PWREN       (1 << 28)
#define RCC_APB1PCENR_DACEN       (1 << 29)

/****************************************************************************
 * Flash Access Control (FLASH_ACTLR)
 * Must set wait states before increasing SYSCLK.
 ****************************************************************************/

#define CH32V307_FLASH_ACTLR      (CH32V307_FLASH_R_BASE + 0x00)
#define FLASH_ACTLR_LATENCY_SHIFT 0
#define FLASH_ACTLR_LATENCY_MASK  (0x7 << FLASH_ACTLR_LATENCY_SHIFT)
#define FLASH_ACTLR_LATENCY_0WS   0  /* 0 wait states: SYSCLK <= 32MHz */
#define FLASH_ACTLR_LATENCY_1WS   1  /* 1 wait state:  SYSCLK <= 64MHz */
#define FLASH_ACTLR_LATENCY_2WS   2  /* 2 wait states: SYSCLK <= 96MHz */
#define FLASH_ACTLR_LATENCY_3WS   3  /* 3 wait states: SYSCLK <= 128MHz */
#define FLASH_ACTLR_LATENCY_4WS   4  /* 4 wait states: SYSCLK <= 144MHz */

#endif /* __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_RCC_H */
