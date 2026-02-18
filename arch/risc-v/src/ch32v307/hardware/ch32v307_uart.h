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
 * arch/risc-v/src/ch32v307/hardware/ch32v307_uart.h
 *
 * USART/UART register definitions for CH32V307.
 * Identical to STM32F103 USART registers.
 * CH32V307 has 8 serial ports: USART1-3 (sync capable), UART4-8 (async).
 *
 * On EVT-R1 board:
 *   USART1 TX=PA9, RX=PA10 (directly accessible via headers)
 *   WCH-Link serial port connects to USART1 by default
 ****************************************************************************/

#ifndef __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_UART_H
#define __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_UART_H

#include "ch32v307_memorymap.h"

/****************************************************************************
 * Register Offsets (same for all USART/UART instances)
 ****************************************************************************/

#define CH32V307_USART_STATR_OFFSET   0x00  /* Status register */
#define CH32V307_USART_DATAR_OFFSET   0x04  /* Data register */
#define CH32V307_USART_BRR_OFFSET     0x08  /* Baud rate register */
#define CH32V307_USART_CTLR1_OFFSET   0x0C  /* Control register 1 */
#define CH32V307_USART_CTLR2_OFFSET   0x10  /* Control register 2 */
#define CH32V307_USART_CTLR3_OFFSET   0x14  /* Control register 3 */
#define CH32V307_USART_GPR_OFFSET     0x18  /* Guard time and prescaler */

/****************************************************************************
 * Absolute Register Addresses — USART1 (APB2, up to 144MHz bus)
 ****************************************************************************/

#define CH32V307_USART1_STATR     (CH32V307_USART1_BASE + CH32V307_USART_STATR_OFFSET)
#define CH32V307_USART1_DATAR    (CH32V307_USART1_BASE + CH32V307_USART_DATAR_OFFSET)
#define CH32V307_USART1_BRR      (CH32V307_USART1_BASE + CH32V307_USART_BRR_OFFSET)
#define CH32V307_USART1_CTLR1    (CH32V307_USART1_BASE + CH32V307_USART_CTLR1_OFFSET)
#define CH32V307_USART1_CTLR2    (CH32V307_USART1_BASE + CH32V307_USART_CTLR2_OFFSET)
#define CH32V307_USART1_CTLR3    (CH32V307_USART1_BASE + CH32V307_USART_CTLR3_OFFSET)
#define CH32V307_USART1_GPR      (CH32V307_USART1_BASE + CH32V307_USART_GPR_OFFSET)

/****************************************************************************
 * Absolute Register Addresses — USART2 (APB1, up to 72MHz bus)
 ****************************************************************************/

#define CH32V307_USART2_STATR    (CH32V307_USART2_BASE + CH32V307_USART_STATR_OFFSET)
#define CH32V307_USART2_DATAR    (CH32V307_USART2_BASE + CH32V307_USART_DATAR_OFFSET)
#define CH32V307_USART2_BRR      (CH32V307_USART2_BASE + CH32V307_USART_BRR_OFFSET)
#define CH32V307_USART2_CTLR1    (CH32V307_USART2_BASE + CH32V307_USART_CTLR1_OFFSET)
#define CH32V307_USART2_CTLR2    (CH32V307_USART2_BASE + CH32V307_USART_CTLR2_OFFSET)
#define CH32V307_USART2_CTLR3    (CH32V307_USART2_BASE + CH32V307_USART_CTLR3_OFFSET)
#define CH32V307_USART2_GPR      (CH32V307_USART2_BASE + CH32V307_USART_GPR_OFFSET)

/****************************************************************************
 * Absolute Register Addresses — USART3 (APB1)
 ****************************************************************************/

#define CH32V307_USART3_STATR    (CH32V307_USART3_BASE + CH32V307_USART_STATR_OFFSET)
#define CH32V307_USART3_DATAR    (CH32V307_USART3_BASE + CH32V307_USART_DATAR_OFFSET)
#define CH32V307_USART3_BRR      (CH32V307_USART3_BASE + CH32V307_USART_BRR_OFFSET)
#define CH32V307_USART3_CTLR1    (CH32V307_USART3_BASE + CH32V307_USART_CTLR1_OFFSET)
#define CH32V307_USART3_CTLR2    (CH32V307_USART3_BASE + CH32V307_USART_CTLR2_OFFSET)
#define CH32V307_USART3_CTLR3    (CH32V307_USART3_BASE + CH32V307_USART_CTLR3_OFFSET)
#define CH32V307_USART3_GPR      (CH32V307_USART3_BASE + CH32V307_USART_GPR_OFFSET)

/****************************************************************************
 * STATR — Status Register
 ****************************************************************************/

#define USART_STATR_PE            (1 << 0)   /* Parity error */
#define USART_STATR_FE            (1 << 1)   /* Framing error */
#define USART_STATR_NE            (1 << 2)   /* Noise error */
#define USART_STATR_ORE           (1 << 3)   /* Overrun error */
#define USART_STATR_IDLE          (1 << 4)   /* IDLE line detected */
#define USART_STATR_RXNE          (1 << 5)   /* Read data register not empty */
#define USART_STATR_TC            (1 << 6)   /* Transmission complete */
#define USART_STATR_TXE           (1 << 7)   /* Transmit data register empty */
#define USART_STATR_LBD           (1 << 8)   /* LIN break detection */
#define USART_STATR_CTS           (1 << 9)   /* CTS flag */

/****************************************************************************
 * DATAR — Data Register
 ****************************************************************************/

#define USART_DATAR_MASK          0x1ff       /* 9-bit data (bits 0-8) */

/****************************************************************************
 * BRR — Baud Rate Register
 *
 * BRR = PCLK / (16 * baud)
 * For USART1: PCLK = PCLK2 (APB2)
 * For USART2-3, UART4-8: PCLK = PCLK1 (APB1)
 *
 * BRR[15:4] = mantissa (USARTDIV integer part)
 * BRR[3:0]  = fraction (USARTDIV fractional part, 1/16ths)
 ****************************************************************************/

#define USART_BRR_FRAC_SHIFT      0
#define USART_BRR_FRAC_MASK       (0xf << USART_BRR_FRAC_SHIFT)
#define USART_BRR_MANT_SHIFT      4
#define USART_BRR_MANT_MASK       (0xfff << USART_BRR_MANT_SHIFT)

/****************************************************************************
 * CTLR1 — Control Register 1
 ****************************************************************************/

#define USART_CTLR1_SBK          (1 << 0)   /* Send break */
#define USART_CTLR1_RWU          (1 << 1)   /* Receiver wakeup */
#define USART_CTLR1_RE           (1 << 2)   /* Receiver enable */
#define USART_CTLR1_TE           (1 << 3)   /* Transmitter enable */
#define USART_CTLR1_IDLEIE       (1 << 4)   /* IDLE interrupt enable */
#define USART_CTLR1_RXNEIE       (1 << 5)   /* RXNE interrupt enable */
#define USART_CTLR1_TCIE         (1 << 6)   /* TC interrupt enable */
#define USART_CTLR1_TXEIE        (1 << 7)   /* TXE interrupt enable */
#define USART_CTLR1_PEIE         (1 << 8)   /* PE interrupt enable */
#define USART_CTLR1_PS           (1 << 9)   /* Parity selection: 0=even, 1=odd */
#define USART_CTLR1_PCE          (1 << 10)  /* Parity control enable */
#define USART_CTLR1_WAKE         (1 << 11)  /* Wakeup method */
#define USART_CTLR1_M            (1 << 12)  /* Word length: 0=8bit, 1=9bit */
#define USART_CTLR1_UE           (1 << 13)  /* USART enable */

/****************************************************************************
 * CTLR2 — Control Register 2
 ****************************************************************************/

#define USART_CTLR2_ADD_SHIFT     0
#define USART_CTLR2_ADD_MASK      (0xf << USART_CTLR2_ADD_SHIFT)
#define USART_CTLR2_LBDL          (1 << 5)   /* LIN break detection length */
#define USART_CTLR2_LBDIE         (1 << 6)   /* LIN break detection IE */
#define USART_CTLR2_LBCL          (1 << 8)   /* Last bit clock pulse */
#define USART_CTLR2_CPHA          (1 << 9)   /* Clock phase */
#define USART_CTLR2_CPOL          (1 << 10)  /* Clock polarity */
#define USART_CTLR2_CLKEN         (1 << 11)  /* Clock enable (sync mode) */
#define USART_CTLR2_STOP_SHIFT    12
#define USART_CTLR2_STOP_MASK     (0x3 << USART_CTLR2_STOP_SHIFT)
#define USART_CTLR2_STOP_1        (0x0 << USART_CTLR2_STOP_SHIFT)  /* 1 stop bit */
#define USART_CTLR2_STOP_05       (0x1 << USART_CTLR2_STOP_SHIFT)  /* 0.5 stop bit */
#define USART_CTLR2_STOP_2        (0x2 << USART_CTLR2_STOP_SHIFT)  /* 2 stop bits */
#define USART_CTLR2_STOP_15       (0x3 << USART_CTLR2_STOP_SHIFT)  /* 1.5 stop bits */
#define USART_CTLR2_LINEN         (1 << 14)  /* LIN mode enable */

/****************************************************************************
 * CTLR3 — Control Register 3
 ****************************************************************************/

#define USART_CTLR3_EIE           (1 << 0)   /* Error interrupt enable */
#define USART_CTLR3_IREN          (1 << 1)   /* IrDA mode enable */
#define USART_CTLR3_IRLP          (1 << 2)   /* IrDA low power */
#define USART_CTLR3_HDSEL         (1 << 3)   /* Half-duplex selection */
#define USART_CTLR3_NACK          (1 << 4)   /* Smartcard NACK enable */
#define USART_CTLR3_SCEN          (1 << 5)   /* Smartcard mode enable */
#define USART_CTLR3_DMAR          (1 << 6)   /* DMA enable receiver */
#define USART_CTLR3_DMAT          (1 << 7)   /* DMA enable transmitter */
#define USART_CTLR3_RTSE          (1 << 8)   /* RTS enable */
#define USART_CTLR3_CTSE          (1 << 9)   /* CTS enable */
#define USART_CTLR3_CTSIE         (1 << 10)  /* CTS interrupt enable */

/****************************************************************************
 * IRQ Numbers for USART/UART (external IRQ offset from PFIC base)
 * These are the peripheral IRQ numbers (add 16 for absolute PFIC vector)
 ****************************************************************************/


/****************************************************************************
 * Helper: Compute BRR value from bus clock and desired baud rate
 ****************************************************************************/

#define USART_BRR_VALUE(pclk, baud) \
  ((((pclk) + ((baud) * 8)) / ((baud) * 16)) << USART_BRR_MANT_SHIFT | \
   (((((pclk) + ((baud) / 2)) / (baud)) & 0xf)))

#endif /* __ARCH_RISCV_SRC_CH32V307_HARDWARE_CH32V307_UART_H */
