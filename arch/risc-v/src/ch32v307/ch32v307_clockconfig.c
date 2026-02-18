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
 * arch/risc-v/src/ch32v307/ch32v307_clockconfig.c
 *
 * CH32V307 Clock Configuration — 144MHz PLL from 8MHz HSE
 *
 * CRITICAL: CH32V307VCT6 is the D8C variant, NOT D8!
 * The PLL multiplier encoding is COMPLETELY DIFFERENT on D8C:
 *
 *   D8:   CFGR0[21:18] = (multiplier - 2), standard STM32 encoding
 *   D8C:  CFGR0[21:18] uses a remapped table:
 *         0x0 = x18,  0x1 = x3,  0x2 = x4,  ... 0xF = x16
 *
 * So for x18 on D8C, the PLLMULL field must be 0x00000000 (all zeros).
 * The WCH SDK confirms this: RCC_PLLMULL18_EXTEN = 0x00000000
 *
 * Clock Tree (after configuration):
 *   HSE (8MHz) -> PLL x18 -> SYSCLK (144MHz)
 *     -> AHB /1  -> HCLK  = 144MHz
 *     -> APB1 /2 -> PCLK1 = 72MHz  (USART2-5, TIM2-7, I2C, SPI2/3)
 *     -> APB2 /1 -> PCLK2 = 144MHz (USART1, TIM1, SPI1, ADC)
 *
 * Reference: WCH SDK system_ch32v30x.c SetSysClockTo144_HSE()
 *            ch32v30x.h RCC_PLLMULL18_EXTEN definition
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

#include "ch32v307.h"

/****************************************************************************
 * RCC Register Definitions
 * RCC base = 0x40021000 (CH32V307_RCC_BASE from memorymap.h)
 ****************************************************************************/

#define RCC_CTLR_OFFSET       0x00  /* Clock control */
#define RCC_CFGR0_OFFSET      0x04  /* Clock config */
#define RCC_INTR_OFFSET       0x08  /* Clock interrupt */

/* RCC_CTLR bits */

#define RCC_HSION             (1 << 0)
#define RCC_HSIRDY            (1 << 1)
#define RCC_HSEON             (1 << 16)
#define RCC_HSERDY            (1 << 17)
#define RCC_PLLON             (1 << 24)
#define RCC_PLLRDY            (1 << 25)

/* RCC_CFGR0 bits */

#define RCC_SW_MASK           (0x3 << 0)
#define RCC_SW_PLL            (0x2 << 0)
#define RCC_SWS_MASK          (0x3 << 2)
#define RCC_SWS_PLL           (0x2 << 2)    /* = 0x08 */

#define RCC_HPRE_MASK         (0xF << 4)
#define RCC_HPRE_DIV1         (0x0 << 4)

#define RCC_PPRE1_MASK        (0x7 << 8)
#define RCC_PPRE1_DIV2        (0x4 << 8)

#define RCC_PPRE2_MASK        (0x7 << 11)
#define RCC_PPRE2_DIV1        (0x0 << 11)

/* PLL source and prescaler */

#define RCC_PLLSRC            (1 << 16)     /* PLL source select bit */
#define RCC_PLLSRC_HSE        (1 << 16)     /* PLL source = HSE */
#define RCC_PLLXTPRE          (1 << 17)     /* HSE divider for PLL */
#define RCC_PLLXTPRE_HSE      (0 << 17)     /* HSE not divided */

/* PLL multiplier — CFGR0[21:18], 4-bit field
 *
 * CH32V307VCT6 (D8C variant) encoding from WCH SDK ch32v30x.h:
 *   RCC_PLLMULL18_EXTEN = 0x00000000   -> x18
 *   RCC_PLLMULL3_EXTEN  = 0x00040000   -> x3
 *   RCC_PLLMULL4_EXTEN  = 0x00080000   -> x4
 *   ...
 *   RCC_PLLMULL16_EXTEN = 0x003C0000   -> x16
 */

#define RCC_PLLMULL_MASK      (0xF << 18)   /* 0x003C0000 */
#define RCC_PLLMULL18_D8C     (0x00000000)  /* x18 on D8C = field value 0 */

/* Flash registers */


/****************************************************************************
 * Raw UART helpers for debug during clock switch
 ****************************************************************************/

static inline void raw_putc(char c)
{
  while (!(*(volatile uint32_t *)0x40013800 & (1 << 7)))
    {
    }

  *(volatile uint32_t *)0x40013804 = (uint32_t)c;

  while (!(*(volatile uint32_t *)0x40013800 & (1 << 6)))
    {
    }
}

static void raw_puts(const char *s)
{
  while (*s)
    {
      raw_putc(*s++);
    }
}

static void raw_puthex(uint32_t val)
{
  static const char hex[] = "0123456789ABCDEF";
  int i;

  raw_puts("0x");
  for (i = 28; i >= 0; i -= 4)
    {
      raw_putc(hex[(val >> i) & 0xF]);
    }
}

/****************************************************************************
 * Public Function: ch32v307_clockconfig
 *
 * Call from __ch32v307_start() AFTER early UART init but BEFORE nx_start().
 *
 * On success: SYSCLK=144MHz, HCLK=144MHz, PCLK1=72MHz, PCLK2=144MHz
 * On failure: stays on 8MHz HSI, prints error message
 ****************************************************************************/

void ch32v307_clockconfig(void)
{
  volatile uint32_t timeout;
  uint32_t reg;

  raw_puts("[CLK] Configuring 144MHz PLL from HSE (D8C)\r\n");

  /* ---- Step 1: Enable HSE and wait for ready ---- */

  reg = getreg32(CH32V307_RCC_BASE + RCC_CTLR_OFFSET);
  reg |= RCC_HSEON;
  putreg32(reg, CH32V307_RCC_BASE + RCC_CTLR_OFFSET);

  timeout = 0x10000;
  while (!(getreg32(CH32V307_RCC_BASE + RCC_CTLR_OFFSET) & RCC_HSERDY))
    {
      if (--timeout == 0)
        {
          raw_puts("[CLK] ERR: HSE not ready, staying on 8MHz HSI\r\n");
          return;
        }
    }

  raw_puts("[CLK] HSE ready\r\n");

  /* ---- Step 2: Flash wait states (2 WS for 144MHz) ---- */

  putreg32(0x02, CH32V307_FLASH_R_BASE + 0x00);  /* ACTLR: 2 wait states */

  /* ---- Step 3: Configure prescalers BEFORE switching to PLL ----
   *   AHB  = SYSCLK / 1  -> HCLK  = 144MHz
   *   APB1 = HCLK   / 2  -> PCLK1 = 72MHz  (must be <= 72MHz)
   *   APB2 = HCLK   / 1  -> PCLK2 = 144MHz
   *
   * Match WCH SDK: use |= like they do (fields are 0 after reset)
   */

  reg = getreg32(CH32V307_RCC_BASE + RCC_CFGR0_OFFSET);
  reg |= RCC_HPRE_DIV1;
  reg |= RCC_PPRE2_DIV1;
  reg |= RCC_PPRE1_DIV2;
  putreg32(reg, CH32V307_RCC_BASE + RCC_CFGR0_OFFSET);

  /* ---- Step 4: Configure PLL ----
   *   Source: HSE (8MHz, not divided)
   *   Multiplier: x18 -> 144MHz
   *
   *   D8C encoding: RCC_PLLMULL18_EXTEN = 0x00000000
   *   So after clearing PLLSRC|PLLXTPRE|PLLMULL bits,
   *   we only need to set PLLSRC_HSE (bit 16).
   *   PLLMULL stays 0 = x18 on D8C. PLLXTPRE stays 0 = no divide.
   */

  /* Clear PLL configuration bits */

  reg = getreg32(CH32V307_RCC_BASE + RCC_CFGR0_OFFSET);
  reg &= ~(RCC_PLLSRC | RCC_PLLXTPRE | RCC_PLLMULL_MASK);

  /* Set PLL source=HSE, HSE not divided, multiplier=x18 (=0x00000000) */

  reg |= (RCC_PLLSRC_HSE | RCC_PLLXTPRE_HSE | RCC_PLLMULL18_D8C);
  putreg32(reg, CH32V307_RCC_BASE + RCC_CFGR0_OFFSET);

  /* ---- Step 5: Enable PLL and wait for lock ---- */

  reg = getreg32(CH32V307_RCC_BASE + RCC_CTLR_OFFSET);
  reg |= RCC_PLLON;
  putreg32(reg, CH32V307_RCC_BASE + RCC_CTLR_OFFSET);

  timeout = 0x10000;
  while (!(getreg32(CH32V307_RCC_BASE + RCC_CTLR_OFFSET) & RCC_PLLRDY))
    {
      if (--timeout == 0)
        {
          raw_puts("[CLK] ERR: PLL not locked, staying on 8MHz HSI\r\n");
          return;
        }
    }

  raw_puts("[CLK] PLL locked\r\n");

  /* ---- Step 6: Switch SYSCLK to PLL ---- */

  reg = getreg32(CH32V307_RCC_BASE + RCC_CFGR0_OFFSET);
  reg &= ~RCC_SW_MASK;
  reg |= RCC_SW_PLL;
  putreg32(reg, CH32V307_RCC_BASE + RCC_CFGR0_OFFSET);

  /* Wait for SWS to confirm PLL is active (SWS = 0x08) */

  timeout = 0x10000;
  while ((getreg32(CH32V307_RCC_BASE + RCC_CFGR0_OFFSET) & RCC_SWS_MASK)
         != RCC_SWS_PLL)
    {
      if (--timeout == 0)
        {
          raw_puts("[CLK] ERR: SYSCLK switch failed\r\n");
          return;
        }
    }

  /* ---- Step 7: Update UART BRR for new PCLK2 (144MHz) ----
   * USART1 is on APB2. BRR = PCLK2 / baud = 144000000 / 115200 = 1250
   * Must update NOW or all subsequent prints are garbled.
   */

  *(volatile uint32_t *)0x40013808 = 144000000 / 115200;

  raw_puts("[CLK] 144MHz active\r\n");

  /* Debug: dump register state */

  raw_puts("[CLK] CTLR=");
  raw_puthex(getreg32(CH32V307_RCC_BASE + RCC_CTLR_OFFSET));
  raw_puts(" CFGR0=");
  raw_puthex(getreg32(CH32V307_RCC_BASE + RCC_CFGR0_OFFSET));
  raw_puts("\r\n");
}
