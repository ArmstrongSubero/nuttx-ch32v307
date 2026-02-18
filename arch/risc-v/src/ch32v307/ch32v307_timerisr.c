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
 * arch/risc-v/src/ch32v307/ch32v307_timerisr.c
 *
 * SysTick timer driver for CH32V307.
 * Uses the WCH SysTick (STK) peripheral at 0xE000F000.
 * Auto-reload mode resets counter to 0 on match.
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/arch.h>
#include <nuttx/irq.h>
#include <nuttx/timers/arch_timer.h>

#include <stdint.h>

#include "riscv_internal.h"
#include "ch32v307.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* SysTick registers — WCH puts these at 0xE000F000 (not 0xE000E010) */


/* CTLR bits */

#define STK_CTLR_STE         (1 << 0)   /* Counter enable */
#define STK_CTLR_STIE        (1 << 1)   /* Interrupt enable */
#define STK_CTLR_STCLK       (1 << 2)   /* 0=HCLK/8, 1=HCLK */
#define STK_CTLR_STRE        (1 << 3)   /* Auto-reload on match */

/* Clock frequency — 8MHz HSI, no PLL */

#ifndef CH32V307_HCLK_FREQ
#  define CH32V307_HCLK_FREQ  144000000
#endif

/* CONFIG_USEC_PER_TICK defaults to 10000 (100 Hz tick rate).
 * reload = HCLK / tick_rate = 8000000 / 100 = 80000 */

#define SYSTICK_RELOAD \
  ((CH32V307_HCLK_FREQ / (1000000 / CONFIG_USEC_PER_TICK)) - 1)

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static int ch32v307_timerisr(int irq, void *context, void *arg)
{
  /* Clear the compare match flag */

  putreg32(0, CH32V307_STK_SR);

  /* Process the timer tick */

  nxsched_process_timer();
  return 0;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void up_timer_initialize(void)
{
  /* Disable SysTick while configuring */

  putreg32(0, CH32V307_STK_CTLR);

  /* Reset counter */

  putreg32(0, CH32V307_STK_CNTL);
  putreg32(0, CH32V307_STK_CNTH);

  /* Set compare value (reload) */

  putreg32((uint32_t)(SYSTICK_RELOAD & 0xffffffff), CH32V307_STK_CMPLR);
  putreg32(0, CH32V307_STK_CMPHR);

  /* Clear status */

  putreg32(0, CH32V307_STK_SR);

  /* Attach the SysTick interrupt handler */

  irq_attach(CH32V307_IRQ_SYSTICK, ch32v307_timerisr, NULL);

  /* Enable SysTick: counter on, interrupt on, HCLK source, auto-reload */

  putreg32(STK_CTLR_STE | STK_CTLR_STIE | STK_CTLR_STCLK | STK_CTLR_STRE,
           CH32V307_STK_CTLR);

  /* Enable the SysTick interrupt in PFIC */

  up_enable_irq(CH32V307_IRQ_SYSTICK);


}