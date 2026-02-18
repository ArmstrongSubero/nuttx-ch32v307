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
 * arch/risc-v/src/ch32v307/ch32v307_start.c
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/init.h>
#include <nuttx/arch.h>
#include <stdint.h>
#include <arch/board/board.h>

#include "riscv_internal.h"
#include "ch32v307.h"
#include "chip.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#ifdef CONFIG_DEBUG_FEATURES
#  define showprogress(c) riscv_lowputc(c)
#else
#  define showprogress(c)
#endif

/* Raw UART helper — starts at 8MHz HSI, 115200 baud.
 * After ch32v307_clockconfig() the BRR is updated for 144MHz. */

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


/* Defined in ch32v307_clockconfig.c */

extern void ch32v307_clockconfig(void);

/****************************************************************************
 * Name: __ch32v307_start
 ****************************************************************************/

void __ch32v307_start(void)
{
  const uint32_t *src;
  uint32_t *dest;

  /* Init UART1 at 8MHz HSI:
   *   Enable USART1 + GPIOA clocks
   *   PA9 = TX (alt push-pull 50MHz)
   *   BRR = 8000000/115200 = 69 = 0x45
   *   Enable USART, TX
   */

  *(volatile uint32_t *)0x40021018 |= (1 << 14) | (1 << 2);
  *(volatile uint32_t *)0x40010804 =
    (*(volatile uint32_t *)0x40010804 & ~(0xf << 4)) | (0xb << 4);
  *(volatile uint32_t *)0x40013808 = 0x45;
  *(volatile uint32_t *)0x4001380C = (1 << 13) | (1 << 3);

  raw_puts("\r\n[START] NuttX CH32V307 boot\r\n");

  /* Clear .bss */

  for (dest = (uint32_t *)_sbss; dest < (uint32_t *)_ebss; )
    {
      *dest++ = 0;
    }

  raw_puts("[BSS] cleared\r\n");

  /* Copy .data from flash to RAM */

  for (src = (const uint32_t *)_eronly,
       dest = (uint32_t *)_sdata; dest < (uint32_t *)_edata; )
    {
      *dest++ = *src++;
    }

  raw_puts("[DATA] copied\r\n");

  /* Switch to 144MHz PLL from HSE.
   * This updates the UART BRR internally so prints still work after.
   * If HSE fails, it stays on 8MHz HSI and prints an error. */

  ch32v307_clockconfig();

  raw_puts("[BOOT] nx_start\r\n");

    nx_start();

  /* Shouldn't get here */

  raw_puts("[PANIC] nx_start returned!\r\n");

  for (; ; )
    {
    }
}
