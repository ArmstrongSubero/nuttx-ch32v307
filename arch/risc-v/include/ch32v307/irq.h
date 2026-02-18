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
 * arch/risc-v/include/ch32v307/irq.h
 *
 * CH32V307 IRQ definitions — WCH uses PFIC (not PLIC/CLIC)
 ****************************************************************************/

#ifndef __ARCH_RISCV_INCLUDE_CH32V307_IRQ_H
#define __ARCH_RISCV_INCLUDE_CH32V307_IRQ_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* CH32V307 Interrupt Numbers
 * PFIC supports interrupts 0-87 (some reserved).
 * Interrupts 0-11 are RISC-V core exceptions/traps.
 * Device interrupts start at 16.
 */

/* RISC-V standard exceptions (mcause values) */

#define CH32V307_IRQ_INSTMISALIGN   0   /* Instruction address misaligned */
#define CH32V307_IRQ_INSTFAULT      1   /* Instruction access fault */
#define CH32V307_IRQ_ILLEGALINST    2   /* Illegal instruction */
#define CH32V307_IRQ_BREAKPOINT     3   /* Breakpoint */
#define CH32V307_IRQ_LOADMISALIGN   4   /* Load address misaligned */
#define CH32V307_IRQ_LOADFAULT      5   /* Load access fault */
#define CH32V307_IRQ_STOREMISALIGN  6   /* Store address misaligned */
#define CH32V307_IRQ_STOREFAULT     7   /* Store access fault */
#define CH32V307_IRQ_ECALL          11  /* Environment call from M-mode */
#define CH32V307_IRQ_MSWI           30  /* Machine software interrupt (for yield) */

/* WCH SysTick interrupt */

#define CH32V307_IRQ_SYSTICK        28  /* SysTick timer */

/* Device interrupts (PFIC interrupt numbers, add 16 for vector offset) */

#define CH32V307_IRQ_WWDG           32  /* Window watchdog */
#define CH32V307_IRQ_PVD            33  /* PVD through EXTI */
#define CH32V307_IRQ_TAMPER         34  /* Tamper */
#define CH32V307_IRQ_RTC            35  /* RTC global */
#define CH32V307_IRQ_FLASH          36  /* Flash global */
#define CH32V307_IRQ_RCC            37  /* RCC global */
#define CH32V307_IRQ_EXTI0          38  /* EXTI Line 0 */
#define CH32V307_IRQ_EXTI1          39  /* EXTI Line 1 */
#define CH32V307_IRQ_EXTI2          40  /* EXTI Line 2 */
#define CH32V307_IRQ_EXTI3          41  /* EXTI Line 3 */
#define CH32V307_IRQ_EXTI4          42  /* EXTI Line 4 */
#define CH32V307_IRQ_DMA1_CH1       43  /* DMA1 Channel 1 */
#define CH32V307_IRQ_DMA1_CH2       44  /* DMA1 Channel 2 */
#define CH32V307_IRQ_DMA1_CH3       45  /* DMA1 Channel 3 */
#define CH32V307_IRQ_DMA1_CH4       46  /* DMA1 Channel 4 */
#define CH32V307_IRQ_DMA1_CH5       47  /* DMA1 Channel 5 */
#define CH32V307_IRQ_DMA1_CH6       48  /* DMA1 Channel 6 */
#define CH32V307_IRQ_DMA1_CH7       49  /* DMA1 Channel 7 */
#define CH32V307_IRQ_ADC1_2         50  /* ADC1 and ADC2 */
#define CH32V307_IRQ_USB_HP_CAN_TX  51  /* USB HP / CAN TX */
#define CH32V307_IRQ_USB_LP_CAN_RX0 52  /* USB LP / CAN RX0 */
#define CH32V307_IRQ_CAN_RX1        53  /* CAN RX1 */
#define CH32V307_IRQ_CAN_SCE        54  /* CAN SCE */
#define CH32V307_IRQ_EXTI9_5        55  /* EXTI Lines 5-9 */
#define CH32V307_IRQ_TIM1_BRK       56  /* TIM1 Break */
#define CH32V307_IRQ_TIM1_UP        57  /* TIM1 Update */
#define CH32V307_IRQ_TIM1_TRG_COM   58  /* TIM1 Trigger and Commutation */
#define CH32V307_IRQ_TIM1_CC        59  /* TIM1 Capture Compare */
#define CH32V307_IRQ_TIM2           60  /* TIM2 global */
#define CH32V307_IRQ_TIM3           61  /* TIM3 global */
#define CH32V307_IRQ_TIM4           62  /* TIM4 global */
#define CH32V307_IRQ_I2C1_EV        63  /* I2C1 Event */
#define CH32V307_IRQ_I2C1_ER        64  /* I2C1 Error */
#define CH32V307_IRQ_I2C2_EV        65  /* I2C2 Event */
#define CH32V307_IRQ_I2C2_ER        66  /* I2C2 Error */
#define CH32V307_IRQ_SPI1           67  /* SPI1 global */
#define CH32V307_IRQ_SPI2           68  /* SPI2 global */
#define CH32V307_IRQ_USART1         69  /* USART1 global */
#define CH32V307_IRQ_USART2         70  /* USART2 global */
#define CH32V307_IRQ_USART3         71  /* USART3 global */
#define CH32V307_IRQ_EXTI15_10      72  /* EXTI Lines 10-15 */
#define CH32V307_IRQ_RTCALARM       73  /* RTC Alarm through EXTI */
#define CH32V307_IRQ_USBFS_WKUP     74  /* USB FS Wakeup */
#define CH32V307_IRQ_TIM8_BRK       75  /* TIM8 Break */
#define CH32V307_IRQ_TIM8_UP        76  /* TIM8 Update */
#define CH32V307_IRQ_TIM8_TRG_COM   77  /* TIM8 Trigger and Commutation */
#define CH32V307_IRQ_TIM8_CC        78  /* TIM8 Capture Compare */
#define CH32V307_IRQ_RNG            79  /* RNG (TRNG) */
#define CH32V307_IRQ_FSMC           80  /* FSMC */
#define CH32V307_IRQ_SDIO           81  /* SDIO */
#define CH32V307_IRQ_TIM5           82  /* TIM5 global */
#define CH32V307_IRQ_SPI3           83  /* SPI3 global */
#define CH32V307_IRQ_UART4          84  /* UART4 global */
#define CH32V307_IRQ_UART5          85  /* UART5 global */
#define CH32V307_IRQ_TIM6           86  /* TIM6 global */
#define CH32V307_IRQ_TIM7           87  /* TIM7 global */
#define CH32V307_IRQ_DMA2_CH1       88  /* DMA2 Channel 1 */
#define CH32V307_IRQ_DMA2_CH2       89  /* DMA2 Channel 2 */
#define CH32V307_IRQ_DMA2_CH3       90  /* DMA2 Channel 3 */
#define CH32V307_IRQ_DMA2_CH4       91  /* DMA2 Channel 4 */
#define CH32V307_IRQ_DMA2_CH5       92  /* DMA2 Channel 5 */
#define CH32V307_IRQ_ETH            93  /* Ethernet global */
#define CH32V307_IRQ_ETH_WKUP       94  /* Ethernet Wakeup */
#define CH32V307_IRQ_CAN2_TX        95  /* CAN2 TX */
#define CH32V307_IRQ_CAN2_RX0       96  /* CAN2 RX0 */
#define CH32V307_IRQ_CAN2_RX1       97  /* CAN2 RX1 */
#define CH32V307_IRQ_CAN2_SCE       98  /* CAN2 SCE */
#define CH32V307_IRQ_OTG_FS         99  /* USB OTG FS */
#define CH32V307_IRQ_USBHS_WKUP     100  /* USB HS Wakeup */
#define CH32V307_IRQ_USBHS          101  /* USB HS global */
#define CH32V307_IRQ_DVP            102  /* DVP (camera) */
#define CH32V307_IRQ_UART6          103  /* UART6 global */
#define CH32V307_IRQ_UART7          104  /* UART7 global */
#define CH32V307_IRQ_UART8          105  /* UART8 global */
#define CH32V307_IRQ_TIM9_BRK       106  /* TIM9 Break */
#define CH32V307_IRQ_TIM9_UP        107  /* TIM9 Update */
#define CH32V307_IRQ_TIM9_TRG_COM   108  /* TIM9 Trigger */
#define CH32V307_IRQ_TIM9_CC        109  /* TIM9 CC */
#define CH32V307_IRQ_TIM10_BRK      110  /* TIM10 Break */
#define CH32V307_IRQ_TIM10_UP       111  /* TIM10 Update */
#define CH32V307_IRQ_TIM10_TRG_COM  112  /* TIM10 Trigger */
#define CH32V307_IRQ_TIM10_CC       113  /* TIM10 CC */
#define CH32V307_IRQ_DMA2_CH6       114  /* DMA2 Channel 6 */
#define CH32V307_IRQ_DMA2_CH7       115  /* DMA2 Channel 7 */
#define CH32V307_IRQ_DMA2_CH8       116 /* DMA2 Channel 8 */
#define CH32V307_IRQ_DMA2_CH9       117 /* DMA2 Channel 9 */
#define CH32V307_IRQ_DMA2_CH10      118 /* DMA2 Channel 10 */
#define CH32V307_IRQ_DMA2_CH11      119 /* DMA2 Channel 11 */

#define NR_IRQS                     120 /* Total number of IRQs */

/* WCH-specific CSRs */

#define CSR_INTSYSCR                0x804  /* Interrupt system control */
#define CSR_CORECFGR                0xBC0  /* Core configuration */

/* INTSYSCR bits */

#define INTSYSCR_INESTEN            (1 << 0)  /* Interrupt nesting enable */
#define INTSYSCR_HWSTKEN            (1 << 1)  /* Hardware stack enable */

#endif /* __ARCH_RISCV_INCLUDE_CH32V307_IRQ_H */
