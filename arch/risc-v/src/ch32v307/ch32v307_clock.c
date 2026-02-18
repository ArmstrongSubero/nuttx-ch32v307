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
 * arch/risc-v/src/ch32v307/ch32v307_clock.c
 *
 * Clock initialization for CH32V307.
 *
 * Default config for EVT-R1 (8MHz HSE crystal):
 *   HSE 8MHz -> PLL x18 -> SYSCLK 144MHz
 *   AHB  /1 -> HCLK  144MHz
 *   APB1 /2 -> PCLK1 72MHz  (max for APB1 peripherals)
 *   APB2 /1 -> PCLK2 144MHz
 *
 * IMPORTANT: Following Matthew Tran's approach — we make no assumptions
 * about prior clock state. We first switch to HSI, then reconfigure.
 * This is safe for both cold boot and bootloader handoff scenarios.
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

#include "ch32v307.h"
#include "hardware/ch32v307_rcc.h"
#include "hardware/ch32v307_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Board clock settings — override in board.h if needed */

#ifndef CH32V307_HSE_FREQ
#  define CH32V307_HSE_FREQ       8000000   /* 8MHz crystal on EVT-R1 */
#endif

#ifndef CH32V307_SYSCLK_FREQ
#  define CH32V307_SYSCLK_FREQ    144000000
#endif

#ifndef CH32V307_HCLK_FREQ
#  define CH32V307_HCLK_FREQ      144000000
#endif

#ifndef CH32V307_PCLK1_FREQ
#  define CH32V307_PCLK1_FREQ     72000000  /* APB1 max 72MHz */
#endif

#ifndef CH32V307_PCLK2_FREQ
#  define CH32V307_PCLK2_FREQ     144000000
#endif

/* PLL multiplier: SYSCLK / HSE = 144 / 8 = 18 */

#define CH32V307_PLL_MUL          18

/* Timeout for oscillator startup */

#define HSE_STARTUP_TIMEOUT       0x1000
#define PLL_STARTUP_TIMEOUT       0x1000

/****************************************************************************
 * Private Functions
 ****************************************************************************/

/****************************************************************************
 * Name: ch32v307_set_flash_latency
 *
 * Description:
 *   Set flash wait states based on HCLK frequency.
 *   MUST be done before increasing clock speed.
 *
 *   0 WS: <= 32MHz
 *   1 WS: <= 64MHz
 *   2 WS: <= 96MHz
 *   3 WS: <= 128MHz
 *   4 WS: <= 144MHz
 ****************************************************************************/

static void ch32v307_set_flash_latency(uint32_t hclk)
{
  uint32_t latency;

  if (hclk <= 32000000)
    {
      latency = FLASH_ACTLR_LATENCY_0WS;
    }
  else if (hclk <= 64000000)
    {
      latency = FLASH_ACTLR_LATENCY_1WS;
    }
  else if (hclk <= 96000000)
    {
      latency = FLASH_ACTLR_LATENCY_2WS;
    }
  else if (hclk <= 128000000)
    {
      latency = FLASH_ACTLR_LATENCY_3WS;
    }
  else
    {
      latency = FLASH_ACTLR_LATENCY_4WS;
    }

  modifyreg32(CH32V307_FLASH_ACTLR,
              FLASH_ACTLR_LATENCY_MASK,
              latency);
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: ch32v307_clockconfig
 *
 * Description:
 *   Configure system clocks. Safe to call from any initial state.
 *
 *   Strategy (from Matthew Tran's baremetal bringup):
 *   1. Enable HSI and switch to it (known good state)
 *   2. Disable PLL (can't modify while running)
 *   3. Set flash wait states for target frequency
 *   4. Enable HSE and wait for ready
 *   5. Configure PLL source and multiplier
 *   6. Enable PLL and wait for lock
 *   7. Set bus prescalers (AHB, APB1, APB2)
 *   8. Switch SYSCLK to PLL
 ****************************************************************************/

void ch32v307_clockconfig(void)
{
  uint32_t regval;
  volatile uint32_t timeout;

  /* Step 1: Enable HSI (8MHz internal) and switch to it.
   * This gives us a known-good clock regardless of prior state. */

  modifyreg32(CH32V307_RCC_CR, 0, RCC_CR_HSION);

  timeout = HSE_STARTUP_TIMEOUT;
  while (!(getreg32(CH32V307_RCC_CR) & RCC_CR_HSIRDY) && --timeout)
    {
    }

  /* Switch SYSCLK to HSI */

  modifyreg32(CH32V307_RCC_CFGR0, RCC_CFGR0_SW_MASK, RCC_CFGR0_SW_HSI);

  while ((getreg32(CH32V307_RCC_CFGR0) & RCC_CFGR0_SWS_MASK)
         != RCC_CFGR0_SWS_HSI)
    {
    }

  /* Step 2: Disable PLL so we can reconfigure it */

  modifyreg32(CH32V307_RCC_CR, RCC_CR_PLLON, 0);

  /* Step 3: Set flash wait states BEFORE increasing clock */

  ch32v307_set_flash_latency(CH32V307_HCLK_FREQ);

  /* Step 4: Enable HSE (external crystal) */

  modifyreg32(CH32V307_RCC_CR, 0, RCC_CR_HSEON);

  timeout = HSE_STARTUP_TIMEOUT;
  while (!(getreg32(CH32V307_RCC_CR) & RCC_CR_HSERDY) && --timeout)
    {
    }

  if (!timeout)
    {
      /* HSE failed to start — fall back to HSI.
       * System will run at 8MHz. Not ideal but won't hang. */

      return;
    }

  /* Step 5: Configure PLL
   *
   * For x18 multiplier (144MHz from 8MHz HSE):
   *   CFGR0: PLLSRC=1 (HSE), PLLXTPRE=0 (no HSE divide)
   *   CFGR0: PLLMUL = 0b1101 for x15... but x18 needs extended config.
   *
   * WCH extended PLL multiplier encoding:
   *   CFGR0[21:18] PLLMUL field:
   *     0000 = x2,  0001 = x3,  ... 1110 = x16
   *     1101 = x18 (WCH extension, NOT standard STM32)
   *     1111 = x18 (alternate encoding)
   *
   * We also set PREDIV1 = /1 in CFGR2 (no pre-division of HSE).
   */

  /* Set PREDIV1 = divide by 1 */

  modifyreg32(CH32V307_RCC_CFGR2,
              RCC_CFGR2_PREDIV1_MASK,
              RCC_CFGR2_PREDIV1(1));

  /* Configure PLL: source = HSE, multiplier = x18 */

  regval = getreg32(CH32V307_RCC_CFGR0);
  regval &= ~(RCC_CFGR0_PLLSRC | RCC_CFGR0_PLLXTPRE | RCC_CFGR0_PLLMUL_MASK);
  regval |= RCC_CFGR0_PLLSRC;          /* PLL source = HSE */
                                         /* PLLXTPRE = 0: HSE not divided */
  regval |= (0xf << RCC_CFGR0_PLLMUL_SHIFT);  /* x18 (WCH encoding: 0b1111) */
  putreg32(regval, CH32V307_RCC_CFGR0);

  /* Step 6: Enable PLL and wait for lock */

  modifyreg32(CH32V307_RCC_CR, 0, RCC_CR_PLLON);

  timeout = PLL_STARTUP_TIMEOUT;
  while (!(getreg32(CH32V307_RCC_CR) & RCC_CR_PLLRDY) && --timeout)
    {
    }

  if (!timeout)
    {
      /* PLL failed to lock — stay on HSI */

      return;
    }

  /* Step 7: Configure bus prescalers
   *
   * AHB:  SYSCLK / 1 = 144MHz (HPRE = 0)
   * APB1: HCLK / 2   = 72MHz  (PPRE1 = 100b = /2)
   * APB2: HCLK / 1   = 144MHz (PPRE2 = 0)
   */

  regval = getreg32(CH32V307_RCC_CFGR0);
  regval &= ~(RCC_CFGR0_HPRE_MASK | RCC_CFGR0_PPRE1_MASK |
               RCC_CFGR0_PPRE2_MASK);
  regval |= RCC_CFGR0_HPRE_DIV1;
  regval |= RCC_CFGR0_PPRE1_DIV2;
  regval |= RCC_CFGR0_PPRE2_DIV1;
  putreg32(regval, CH32V307_RCC_CFGR0);

  /* Step 8: Switch SYSCLK to PLL */

  modifyreg32(CH32V307_RCC_CFGR0, RCC_CFGR0_SW_MASK, RCC_CFGR0_SW_PLL);

  while ((getreg32(CH32V307_RCC_CFGR0) & RCC_CFGR0_SWS_MASK)
         != RCC_CFGR0_SWS_PLL)
    {
    }

  /* Done. System is now running at 144MHz from PLL. */
}
