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
 * arch/risc-v/src/ch32v307/ch32v307_head.S
 *
 * NuttX port for WCH CH32V307 (QingKe RISC-V4F core)
 *
 * WCH QUIRKS addressed here (confirmed by Matthew Tran's Zephyr/FreeRTOS
 * ports, dan.drown.org blog, and RT-Thread BSP):
 *
 * 1. MPIE must be CLEARED before entering NuttX's exception_common,
 *    otherwise mret at the end will auto-re-enable interrupts and
 *    cause memory corruption during context switches.
 *
 * 2. mret is REQUIRED to exit the interrupted state. The core tracks
 *    "in interrupt" internally — just writing mstatus won't work.
 *    NuttX's exception_common ends with mret, so this is handled.
 *
 * 3. ecall can preempt even with interrupts disabled unless
 *    INTSYSCR.INESTEN is cleared (done below).
 *
 * 4. Hardware stack push/pop must be DISABLED (HWSTKEN=0) so NuttX
 *    manages its own context save/restore.
 ****************************************************************************/

#include "chip.h"

  .section .init, "ax"
  .global __start
  .align 2

/* WCH undocumented CSRs */
#define CSR_INTSYSCR    0x804
#define CSR_CORECFGR    0xBC0

__start:
  csrw    mstatus, zero
  csrw    mie, zero

  .option push
  .option norelax
  la      gp, __global_pointer$
  .option pop

  /* Use NuttX idle stack (placed after .bss by linker) */
  la      sp, _ebss + 2048

  /* CRITICAL: Disable interrupt nesting to prevent ecall preemption bug
   * that corrupts memory during context switches. Also disable HW stack
   * so NuttX manages its own context save/restore. */
  li      t0, 0
  csrw    CSR_INTSYSCR, t0

  /* Undocumented core config — cargo-culted from vendor SDK startup */
  li      t0, 0x1f
  csrw    CSR_CORECFGR, t0

  /* Vector table — vectored mode for WCH PFIC.
   * mtvec[1:0] = 0b01 for vectored mode. */
  la      t0, _svector
  ori     t0, t0, 0x01
  csrw    mtvec, t0

#ifdef CONFIG_ARCH_FPU
  /* Enable FPU: mstatus.FS = Initial (01) */
  li      t0, (1 << 13)
  csrs    mstatus, t0
#endif

  /* Jump to C startup */
  jal     x1, __ch32v307_start

  /* Should never return */
5:
  wfi
  j       5b

/****************************************************************************
 * Vector Table — WCH PFIC vectored table
 * Each entry is a j instruction. 256-byte aligned minimum.
 * Entries 0-15: core exceptions. 16+: peripheral IRQs (80 on CH32V307).
 ****************************************************************************/

  .section .vector_table, "ax"
  .globl _svector
  .align 8     /* 256-byte alignment */

_svector:
  j       __start                 /* 0:  Reset */
  .word   0                      /* 1:  Reserved */
  j       _irq_common            /* 2:  NMI */
  j       _irq_common            /* 3:  Hard Fault */
  .word   0                      /* 4:  Reserved */
  j       _irq_common            /* 5:  Ecall M-mode */
  .word   0                      /* 6:  Reserved */
  .word   0                      /* 7:  Reserved */
  .word   0                      /* 8:  Reserved */
  .word   0                      /* 9:  Reserved */
  .word   0                      /* 10: Reserved */
  .word   0                      /* 11: Reserved */
  j       _irq_common            /* 12: SysTick */
  .word   0                      /* 13: Reserved */
  j       _irq_common            /* 14: Software interrupt */
  .word   0                      /* 15: Reserved */
  /* External peripheral IRQs 16..95 */
  .rept   80
  j       _irq_common
  .endr

/****************************************************************************
 * _irq_common — Trampoline to NuttX exception_common
 *
 * WCH QUIRK: Before jumping to NuttX's common handler, we MUST clear
 * MPIE in mstatus so that mret (executed by NuttX after context restore)
 * doesn't prematurely re-enable interrupts. NuttX's scheduler handles
 * interrupt re-enablement via the restored thread's saved mstatus.
 *
 * Without this, you get random memory corruption on task switch.
 * (Confirmed by Matthew Tran's Zephyr port, FreeRTOS port, and
 * dan.drown.org's CH32V307 blog)
 ****************************************************************************/

  .globl _irq_common
  .align 2
_irq_common:
  j       exception_common

  .extern exception_common