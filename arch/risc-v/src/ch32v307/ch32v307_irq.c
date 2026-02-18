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
 * arch/risc-v/src/ch32v307/ch32v307_irq.c
 *
 * PFIC (Programmable Fast Interrupt Controller) driver for CH32V307.
 *
 * WCH's PFIC is NOT a standard RISC-V PLIC or CLIC. It is functionally
 * similar to an ARM NVIC, mapped at 0xE000E000 (same as Cortex-M NVIC).
 *
 * Key differences from standard RISC-V interrupt handling:
 *
 * 1. Vectored dispatch: each IRQ has its own entry in the vector table.
 *    However, we route all vectors through _irq_common -> exception_common
 *    so NuttX can do proper context save/restore.
 *
 * 2. mret required: The core tracks "in interrupt" state internally.
 *    You MUST execute mret to exit, not just re-enable MIE in mstatus.
 *    NuttX's exception_common ends with mret, so this is handled.
 *
 * 3. ecall preemption: ecall can fire even with interrupts disabled
 *    unless INTSYSCR.INESTEN is cleared (done in ch32v307_head.S).
 *
 * 4. Hardware stack: PFIC can auto-push/pop registers on interrupt
 *    entry/exit. We DISABLE this (INTSYSCR.HWSTKEN=0) so NuttX
 *    manages its own context save/restore in exception_common.
 *
 * 5. MPIE must be cleared before entering exception_common to prevent
 *    mret from prematurely re-enabling interrupts. This is done in
 *    the _irq_common trampoline in ch32v307_head.S.
 *
 * 6. Unlike PLIC-based systems, there is NO claim/complete cycle.
 *    mcause directly gives us the interrupt number. The PFIC
 *    auto-clears pending on entry (similar to ARM NVIC).
 *
 * Reference: CH32FV2x_V3xRM.PDF Chapter 7 (PFIC)
 *            Matthew Tran's Zephyr port (dragonlock2/zephyrboards)
 *            dan.drown.org CH32V307 blog posts
 *            RT-Thread BSP (bsp/wch/risc-v/ch32v307v-r1)
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/arch.h>
#include <nuttx/irq.h>

#include <stdint.h>
#include <assert.h>

#include "riscv_internal.h"
#include "chip.h"
#include "ch32v307.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* PFIC register helpers.
 * Enable/disable/pending registers are 32-bit wide, covering 32 IRQs each.
 * Register index = irq / 32, bit position = irq % 32.
 */

#define PFIC_IRQREG_INDEX(irq)    ((irq) >> 5)
#define PFIC_IRQREG_BIT(irq)     (1u << ((irq) & 0x1f))

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_irqinitialize
 *
 * Description:
 *   Initialize the PFIC. Called early in NuttX boot.
 *   Disables all interrupts, clears all pending, sets default priority.
 ****************************************************************************/

void up_irqinitialize(void)
{
  int i;

  /* Disable all external interrupts (4 x 32-bit registers cover IRQ 0..127) */

  for (i = 0; i < 4; i++)
    {
      putreg32((i == 0) ? 0xffff0000 : 0xffffffff, CH32V307_PFIC_IRER(i));
    }

  /* Clear all pending interrupts */

  for (i = 0; i < 4; i++)
    {
      putreg32((i == 0) ? 0xffff0000 : 0xffffffff, CH32V307_PFIC_IPRR(i));
    }

  /* Set all priorities to midpoint (0x80).
   * PFIC has 8-bit priority per IRQ, but only upper 4 bits are
   * implemented (16 priority levels). */

  for (i = 0; i < CH32V307_NUM_IRQ; i++)
    {
      putreg8(0x80, CH32V307_PFIC_IPRIOR(i));
    }

  /* Set interrupt threshold to 0 (allow all priority levels) */

  putreg32(0, CH32V307_PFIC_ITHRESDR);

  /* Attach standard RISC-V exception handlers (ecall, faults, etc.) */

  /* WCH: Enable global interrupt delivery via GINTENR (CSR 0x800).
   * This is a WCH-specific gate that must be enabled in addition to
   * mstatus.MIE. Set once, leave enabled permanently. */
  __asm__ volatile("csrw 0x800, %0" :: "r"(0x6088));
  riscv_exception_attach();

  /* Enable machine timer, software, and external interrupts in mie CSR */
  __asm__ volatile("csrs mie, %0" :: "r"(0x888));

#ifndef CONFIG_SUPPRESS_INTERRUPTS
  /* Enable global machine interrupts */

  up_irq_enable();
#endif
}

/****************************************************************************
 * Name: up_disable_irq
 *
 * Description:
 *   Disable a specific IRQ in the PFIC.
 *   NuttX IRQ number = PFIC vector + RISCV_IRQ_ASYNC (16).
 *   Writing to IRER (Interrupt Reset Enable Register) clears the enable.
 ****************************************************************************/

void up_disable_irq(int irq)
{
  if (irq >= RISCV_IRQ_ASYNC && irq < NR_IRQS)
    {
      int vec = irq - RISCV_IRQ_ASYNC;
      putreg32(PFIC_IRQREG_BIT(vec),
               CH32V307_PFIC_IRER(PFIC_IRQREG_INDEX(vec)));
    }
}

/****************************************************************************
 * Name: up_enable_irq
 *
 * Description:
 *   Enable a specific IRQ in the PFIC.
 *   NuttX IRQ number = PFIC vector + RISCV_IRQ_ASYNC (16).
 *   Writing to IENR (Interrupt Enable Register) sets the enable.
 ****************************************************************************/

void up_enable_irq(int irq)
{
  if (irq >= RISCV_IRQ_ASYNC && irq < NR_IRQS)
    {
      int vec = irq - RISCV_IRQ_ASYNC;
      putreg32(PFIC_IRQREG_BIT(vec),
               CH32V307_PFIC_IENR(PFIC_IRQREG_INDEX(vec)));
    }
}

/****************************************************************************
 * Name: riscv_dispatch_irq
 *
 * Description:
 *   Called from exception_common (NuttX standard trap handler).
 *   Decodes mcause into NuttX IRQ number and dispatches.
 *
 *   WCH PFIC mcause encoding (standard RISC-V):
 *     Bit 31: 1=interrupt, 0=exception
 *     Bits 11:0: cause/vector number
 *
 *   No PLIC claim/complete cycle needed - PFIC auto-clears pending.
 ****************************************************************************/

void *riscv_dispatch_irq(uintreg_t vector, uintreg_t *regs)
{
  int irq;

  if (vector & 0x80000000)
    {
      /* Interrupt: map PFIC vector to NuttX IRQ space */

      irq = (vector & 0xFFF) + RISCV_IRQ_ASYNC;
    }
  else
    {
      /* Exception: use raw cause code */

      irq = vector & 0xFFF;
    }

  regs = riscv_doirq(irq, regs);

  return regs;
}

/****************************************************************************
 * PFIC helper functions
 ****************************************************************************/

void ch32v307_pfic_set_priority(int irq, uint8_t priority)
{
  if (irq >= RISCV_IRQ_ASYNC && irq < NR_IRQS)
    {
      int vec = irq - RISCV_IRQ_ASYNC;
      putreg8(priority, CH32V307_PFIC_IPRIOR(vec));
    }
}

void ch32v307_pfic_clear_pending(int irq)
{
  if (irq >= RISCV_IRQ_ASYNC && irq < NR_IRQS)
    {
      int vec = irq - RISCV_IRQ_ASYNC;
      putreg32(PFIC_IRQREG_BIT(vec),
               CH32V307_PFIC_IPRR(PFIC_IRQREG_INDEX(vec)));
    }
}

/****************************************************************************
 * Name: up_irq_enable
 *
 * Description:
 *   Enable interrupts and return previous mstatus.
 ****************************************************************************/

irqstate_t up_irq_enable(void)
{
  irqstate_t oldstat;
  oldstat = READ_AND_SET_CSR(CSR_MSTATUS, MSTATUS_MIE);
  /* WCH: also enable global interrupts via GINTENR (CSR 0x800) */
  __asm__ volatile("csrw 0x800, %0" :: "r"(0x6088));
  return oldstat;
}

/****************************************************************************
 * Name: riscv_ack_irq
 *
 * Description:
 *   Acknowledge an IRQ. No-op for PFIC (auto-clears on entry).
 ****************************************************************************/

void riscv_ack_irq(int irq)
{
}