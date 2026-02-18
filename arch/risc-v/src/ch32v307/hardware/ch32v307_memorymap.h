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
 * arch/risc-v/src/ch32v307/hardware/ch32v307_memorymap.h
 *
 * Memory map for WCH CH32V307.
 * Peripherals are near-identical to STM32F2xx/F1xx — WCH cloned the
 * peripheral IP from ARM designs and bolted on a RISC-V core.
 ****************************************************************************/

#ifndef __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_MEMORYMAP_H
#define __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_MEMORYMAP_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Flash and SRAM base addresses.
 * QUIRK: Flash at 0x08000000 is aliased to 0x00000000 at boot.
 * BOOT0/BOOT1 pins control boot source:
 *   BOOT0=0 (default on EVT-R1): boot from main flash at 0x0
 *   BOOT0=1, BOOT1=0: system memory (bootloader)
 *   BOOT0=1, BOOT1=1: embedded SRAM
 */

#define CH32V307_FLASH_BASE       0x08000000
#define CH32V307_FLASH_ALIAS      0x00000000  /* Aliased at boot */
#define CH32V307_SRAM_BASE        0x20000000
#define CH32V307_FLASH_SIZE       (256 * 1024)  /* 256KB nominal */
#define CH32V307_SRAM_SIZE        (64 * 1024)   /* 64KB */

/* Peripheral base addresses — APB1, APB2, AHB buses */

#define CH32V307_PERIPH_BASE      0x40000000

/* APB1 peripherals (low-speed bus, max 72MHz) */

#define CH32V307_APB1_BASE        (CH32V307_PERIPH_BASE + 0x00000000)
#define CH32V307_TIM2_BASE        (CH32V307_APB1_BASE + 0x0000)
#define CH32V307_TIM3_BASE        (CH32V307_APB1_BASE + 0x0400)
#define CH32V307_TIM4_BASE        (CH32V307_APB1_BASE + 0x0800)
#define CH32V307_TIM5_BASE        (CH32V307_APB1_BASE + 0x0C00)
#define CH32V307_TIM6_BASE        (CH32V307_APB1_BASE + 0x1000)
#define CH32V307_TIM7_BASE        (CH32V307_APB1_BASE + 0x1400)
#define CH32V307_RTC_BASE         (CH32V307_APB1_BASE + 0x2800)
#define CH32V307_WWDG_BASE        (CH32V307_APB1_BASE + 0x2C00)
#define CH32V307_IWDG_BASE        (CH32V307_APB1_BASE + 0x3000)
#define CH32V307_SPI2_BASE        (CH32V307_APB1_BASE + 0x3800)
#define CH32V307_SPI3_BASE        (CH32V307_APB1_BASE + 0x3C00)
#define CH32V307_USART2_BASE      (CH32V307_APB1_BASE + 0x4400)
#define CH32V307_USART3_BASE      (CH32V307_APB1_BASE + 0x4800)
#define CH32V307_UART4_BASE       (CH32V307_APB1_BASE + 0x4C00)
#define CH32V307_UART5_BASE       (CH32V307_APB1_BASE + 0x5000)
#define CH32V307_I2C1_BASE        (CH32V307_APB1_BASE + 0x5400)
#define CH32V307_I2C2_BASE        (CH32V307_APB1_BASE + 0x5800)
#define CH32V307_USBFS_BASE       (CH32V307_APB1_BASE + 0x5C00)  /* USB FS/OTG */
#define CH32V307_CAN1_BASE        (CH32V307_APB1_BASE + 0x6400)
#define CH32V307_CAN2_BASE        (CH32V307_APB1_BASE + 0x6800)
#define CH32V307_BKP_BASE         (CH32V307_APB1_BASE + 0x6C00)
#define CH32V307_PWR_BASE         (CH32V307_APB1_BASE + 0x7000)
#define CH32V307_DAC_BASE         (CH32V307_APB1_BASE + 0x7400)
#define CH32V307_UART6_BASE       (CH32V307_APB1_BASE + 0x7800)
#define CH32V307_UART7_BASE       (CH32V307_APB1_BASE + 0x7C00)
#define CH32V307_UART8_BASE       (CH32V307_APB1_BASE + 0x8000)

/* APB2 peripherals (high-speed bus, max 144MHz) */

#define CH32V307_APB2_BASE        (CH32V307_PERIPH_BASE + 0x00010000)
#define CH32V307_AFIO_BASE        (CH32V307_APB2_BASE + 0x0000)
#define CH32V307_EXTI_BASE        (CH32V307_APB2_BASE + 0x0400)
#define CH32V307_GPIOA_BASE       (CH32V307_APB2_BASE + 0x0800)
#define CH32V307_GPIOB_BASE       (CH32V307_APB2_BASE + 0x0C00)
#define CH32V307_GPIOC_BASE       (CH32V307_APB2_BASE + 0x1000)
#define CH32V307_GPIOD_BASE       (CH32V307_APB2_BASE + 0x1400)
#define CH32V307_GPIOE_BASE       (CH32V307_APB2_BASE + 0x1800)
#define CH32V307_ADC1_BASE        (CH32V307_APB2_BASE + 0x2400)
#define CH32V307_ADC2_BASE        (CH32V307_APB2_BASE + 0x2800)
#define CH32V307_TIM1_BASE        (CH32V307_APB2_BASE + 0x2C00)
#define CH32V307_SPI1_BASE        (CH32V307_APB2_BASE + 0x3000)
#define CH32V307_TIM8_BASE        (CH32V307_APB2_BASE + 0x3400)
#define CH32V307_USART1_BASE      (CH32V307_APB2_BASE + 0x3800)
#define CH32V307_TIM9_BASE        (CH32V307_APB2_BASE + 0x4C00)
#define CH32V307_TIM10_BASE       (CH32V307_APB2_BASE + 0x5000)

/* AHB peripherals */

#define CH32V307_AHB_BASE         (CH32V307_PERIPH_BASE + 0x00018000)
#define CH32V307_SDIO_BASE        (CH32V307_AHB_BASE + 0x0000)     /* 0x40018000 */

#define CH32V307_DMA1_BASE        (CH32V307_PERIPH_BASE + 0x00020000)
#define CH32V307_DMA2_BASE        (CH32V307_PERIPH_BASE + 0x00020400)
#define CH32V307_RCC_BASE         (CH32V307_PERIPH_BASE + 0x00021000)
#define CH32V307_FLASH_R_BASE     (CH32V307_PERIPH_BASE + 0x00022000)  /* Flash ctrl regs */
#define CH32V307_CRC_BASE         (CH32V307_PERIPH_BASE + 0x00023000)
#define CH32V307_OPA_BASE         (CH32V307_PERIPH_BASE + 0x00026000)

#define CH32V307_ETH_BASE         (CH32V307_PERIPH_BASE + 0x00028000)  /* Ethernet MAC */
#define CH32V307_USBHS_BASE       (CH32V307_PERIPH_BASE + 0x00023400)  /* USB HS (480Mbps) */

/* PFIC — Programmable Fast Interrupt Controller
 * WCH's custom NVIC-like controller. NOT a standard PLIC. */

#define CH32V307_PFIC_BASE        0xE000E000
#define CH32V307_PFIC_ISR(n)      (CH32V307_PFIC_BASE + 0x000 + ((n) * 4))  /* Status */
#define CH32V307_PFIC_IPR(n)      (CH32V307_PFIC_BASE + 0x020 + ((n) * 4))  /* Pending */
#define CH32V307_PFIC_ITHRESDR    (CH32V307_PFIC_BASE + 0x040)  /* Threshold */
#define CH32V307_PFIC_CFGR        (CH32V307_PFIC_BASE + 0x048)  /* Config */
#define CH32V307_PFIC_GISR        (CH32V307_PFIC_BASE + 0x04C)  /* Global status */
#define CH32V307_PFIC_VTFIDR      (CH32V307_PFIC_BASE + 0x050)  /* VTF IRQ ID */
#define CH32V307_PFIC_VTFADDR(n)  (CH32V307_PFIC_BASE + 0x060 + ((n) * 4))
#define CH32V307_PFIC_IENR(n)     (CH32V307_PFIC_BASE + 0x100 + ((n) * 4))  /* Enable set */
#define CH32V307_PFIC_IRER(n)     (CH32V307_PFIC_BASE + 0x180 + ((n) * 4))  /* Enable clear */
#define CH32V307_PFIC_IPSR(n)     (CH32V307_PFIC_BASE + 0x200 + ((n) * 4))  /* Pending set */
#define CH32V307_PFIC_IPRR(n)     (CH32V307_PFIC_BASE + 0x280 + ((n) * 4))  /* Pending clear */
#define CH32V307_PFIC_IACTR(n)    (CH32V307_PFIC_BASE + 0x300 + ((n) * 4))  /* Active */
#define CH32V307_PFIC_IPRIOR(n)   (CH32V307_PFIC_BASE + 0x400 + (n))        /* Priority */
#define CH32V307_PFIC_SCTLR       (CH32V307_PFIC_BASE + 0xD10)  /* System control */

/* SysTick (built into PFIC, at same base as ARM SysTick) */

#define CH32V307_STK_BASE         0xE000F000
#define CH32V307_STK_CTLR         (CH32V307_STK_BASE + 0x00)  /* Control */
#define CH32V307_STK_SR           (CH32V307_STK_BASE + 0x04)  /* Status */
#define CH32V307_STK_CNTL         (CH32V307_STK_BASE + 0x08)  /* Count low */
#define CH32V307_STK_CNTH         (CH32V307_STK_BASE + 0x0C)  /* Count high */
#define CH32V307_STK_CMPLR        (CH32V307_STK_BASE + 0x10)  /* Compare low */
#define CH32V307_STK_CMPHR        (CH32V307_STK_BASE + 0x14)  /* Compare high */

/* Number of external interrupts (IRQ 16..95 = 80 peripheral IRQs) */

#define CH32V307_IRQ_FIRST_EXT    16
#define CH32V307_NUM_EXT_IRQ      80
#define CH32V307_NUM_IRQ          (CH32V307_IRQ_FIRST_EXT + CH32V307_NUM_EXT_IRQ)

/* Idle thread stack — placed right after .bss */
#ifndef __ASSEMBLY__
#define CH32V307_IDLESTACK_BASE  (uintptr_t)_ebss
#else
#define CH32V307_IDLESTACK_BASE  _ebss
#endif
#define CH32V307_IDLESTACK_TOP  (CH32V307_IDLESTACK_BASE + SMP_STACK_SIZE)


#endif /* __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_MEMORYMAP_H */
