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
 * arch/risc-v/src/ch32v307/ch32v307_serial.c
 *
 * USART driver for CH32V307. Supports USART1 as the NSH console.
 *
 * On EVT-R1: USART1 TX=PA9, RX=PA10, routed through on-board WCH-Link
 * serial port. Shows up as USB serial (WCH-Link SERIAL) on host PC.
 *
 * USART1 is on APB2 bus (PCLK2 = 144MHz).
 * USART2/3, UART4-8 are on APB1 bus (PCLK1 = 72MHz).
 *
 * Register layout identical to STM32F103 USART.
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/arch.h>
#include <nuttx/serial/serial.h>
#include <nuttx/irq.h>

#include <stdint.h>
#include <stdbool.h>
#include <errno.h>

#include "riscv_internal.h"
#include "ch32v307.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#ifndef CONFIG_UART_BAUD
#  define CONFIG_UART_BAUD    115200
#endif

#ifndef CH32V307_PCLK2_FREQ
#  define CH32V307_PCLK2_FREQ 144000000  /* USART1 bus clock */
#endif

#ifndef CH32V307_PCLK1_FREQ
#  define CH32V307_PCLK1_FREQ 72000000   /* USART2-3, UART4-8 bus clock */
#endif

/* Console UART — default USART1 */

#define CONSOLE_BASE          CH32V307_USART1_BASE
#define CONSOLE_IRQ           CH32V307_IRQ_USART1
#define CONSOLE_PCLK          CH32V307_PCLK2_FREQ
#define CONSOLE_BAUD          CONFIG_UART_BAUD

/****************************************************************************
 * Private Types
 ****************************************************************************/

struct ch32v307_uart_s
{
  uint32_t base;       /* USART base address */
  uint32_t pclk;       /* Peripheral clock frequency */
  uint32_t baud;       /* Configured baud rate */
  int      irq;        /* IRQ number */
};

/****************************************************************************
 * Private Function Prototypes
 ****************************************************************************/

static int  ch32v307_uart_setup(struct uart_dev_s *dev);
static void ch32v307_uart_shutdown(struct uart_dev_s *dev);
static int  ch32v307_uart_attach(struct uart_dev_s *dev);
static void ch32v307_uart_detach(struct uart_dev_s *dev);
static int  ch32v307_uart_interrupt(int irq, void *context, void *arg);
static int  ch32v307_uart_ioctl(struct file *filep, int cmd,
                                unsigned long arg);
static int  ch32v307_uart_receive(struct uart_dev_s *dev,
                                  unsigned int *status);
static void ch32v307_uart_rxint(struct uart_dev_s *dev, bool enable);
static bool ch32v307_uart_rxavailable(struct uart_dev_s *dev);
static void ch32v307_uart_send(struct uart_dev_s *dev, int ch);
static void ch32v307_uart_txint(struct uart_dev_s *dev, bool enable);
static bool ch32v307_uart_txready(struct uart_dev_s *dev);
static bool ch32v307_uart_txempty(struct uart_dev_s *dev);

/****************************************************************************
 * Private Data
 ****************************************************************************/

static const struct uart_ops_s g_uart_ops =
{
  .setup       = ch32v307_uart_setup,
  .shutdown    = ch32v307_uart_shutdown,
  .attach      = ch32v307_uart_attach,
  .detach      = ch32v307_uart_detach,
  .ioctl       = ch32v307_uart_ioctl,
  .receive     = ch32v307_uart_receive,
  .rxint       = ch32v307_uart_rxint,
  .rxavailable = ch32v307_uart_rxavailable,
  .send        = ch32v307_uart_send,
  .txint       = ch32v307_uart_txint,
  .txready     = ch32v307_uart_txready,
  .txempty     = ch32v307_uart_txempty,
};

/* USART1 instance */

static struct ch32v307_uart_s g_usart1_priv =
{
  .base = CH32V307_USART1_BASE,
  .pclk = CH32V307_PCLK2_FREQ,
  .baud = CONSOLE_BAUD,
  .irq  = CH32V307_IRQ_USART1,
};

static char g_usart1_rxbuf[64];
static char g_usart1_txbuf[64];

static struct uart_dev_s g_usart1_dev =
{
  .recv =
    {
      .size   = sizeof(g_usart1_rxbuf),
      .buffer = g_usart1_rxbuf,
    },
  .xmit =
    {
      .size   = sizeof(g_usart1_txbuf),
      .buffer = g_usart1_txbuf,
    },
  .ops  = &g_uart_ops,
  .priv = &g_usart1_priv,
};

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static inline uint32_t uart_getreg(struct ch32v307_uart_s *priv,
                                   uint32_t offset)
{
  return getreg32(priv->base + offset);
}

static inline void uart_putreg(struct ch32v307_uart_s *priv,
                               uint32_t offset, uint32_t value)
{
  putreg32(value, priv->base + offset);
}

/****************************************************************************
 * Name: ch32v307_uart_setbaud
 *
 * Description:
 *   Configure baud rate. BRR = PCLK / (16 * baud).
 *   The register holds mantissa in [15:4] and fraction in [3:0].
 ****************************************************************************/

static void ch32v307_uart_setbaud(struct ch32v307_uart_s *priv)
{
  uint32_t divider;
  uint32_t mantissa;
  uint32_t fraction;

  /* divider = PCLK / baud (fixed-point with 4 fractional bits) */

  divider  = (priv->pclk + (priv->baud / 2)) / priv->baud;
  mantissa = divider >> 4;
  fraction = divider & 0x0f;

  uart_putreg(priv, CH32V307_USART_BRR_OFFSET,
              (mantissa << USART_BRR_MANT_SHIFT) | fraction);
}

/****************************************************************************
 * UART ops implementation
 ****************************************************************************/

static int ch32v307_uart_setup(struct uart_dev_s *dev)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;

  /* Enable USART1 clock and GPIOA clock for TX/RX pins.
   * USART1 is on APB2. PA9=TX, PA10=RX. */

  modifyreg32(CH32V307_RCC_APB2PCENR, 0,
              RCC_APB2PCENR_USART1EN | RCC_APB2PCENR_IOPAEN);

  /* Configure PA9 (TX) as alternate function push-pull, 50MHz.
   * GPIO CRH for pins 8-15. Pin 9: bits [7:4]
   *   MODE = 11 (50MHz output), CNF = 10 (AF push-pull) = 0xB */

  modifyreg32(CH32V307_GPIOA_BASE + 0x04,  /* CRH */
              (0xf << 4),                    /* clear pin 9 config */
              (0xb << 4));                   /* AF push-pull 50MHz */

  /* Configure PA10 (RX) as floating input.
   * Pin 10: bits [11:8]
   *   MODE = 00 (input), CNF = 01 (floating) = 0x4 */

  modifyreg32(CH32V307_GPIOA_BASE + 0x04,  /* CRH */
              (0xf << 8),                    /* clear pin 10 config */
              (0x4 << 8));                   /* floating input */

  /* Configure USART: 8N1 */

  uart_putreg(priv, CH32V307_USART_CTLR2_OFFSET, USART_CTLR2_STOP_1);
  uart_putreg(priv, CH32V307_USART_CTLR3_OFFSET, 0);

  /* Set baud rate */

  ch32v307_uart_setbaud(priv);

  /* Enable USART, TX, and RX */

  uart_putreg(priv, CH32V307_USART_CTLR1_OFFSET,
              USART_CTLR1_UE | USART_CTLR1_TE | USART_CTLR1_RE);

  return OK;
}

static void ch32v307_uart_shutdown(struct uart_dev_s *dev)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;

  /* Disable USART */

  uart_putreg(priv, CH32V307_USART_CTLR1_OFFSET, 0);
}

static int ch32v307_uart_attach(struct uart_dev_s *dev)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;

  irq_attach(priv->irq, ch32v307_uart_interrupt, dev);
  up_enable_irq(priv->irq);

  return OK;
}

static void ch32v307_uart_detach(struct uart_dev_s *dev)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;

  up_disable_irq(priv->irq);
  irq_detach(priv->irq);
}

static int ch32v307_uart_interrupt(int irq, void *context, void *arg)
{
  struct uart_dev_s *dev = (struct uart_dev_s *)arg;
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;
  uint32_t status;

  status = uart_getreg(priv, CH32V307_USART_STATR_OFFSET);

  /* RX not empty — character received */

  if (status & USART_STATR_RXNE)
    {
      uart_recvchars(dev);
    }

  /* TX empty — ready for next character */

  if (status & USART_STATR_TXE)
    {
      uart_xmitchars(dev);
    }

  return OK;
}

static int ch32v307_uart_ioctl(struct file *filep, int cmd,
                               unsigned long arg)
{
  return -ENOTTY;
}

static int ch32v307_uart_receive(struct uart_dev_s *dev,
                                 unsigned int *status)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;

  *status = uart_getreg(priv, CH32V307_USART_STATR_OFFSET);
  return (int)(uart_getreg(priv, CH32V307_USART_DATAR_OFFSET) &
               USART_DATAR_MASK);
}

static void ch32v307_uart_rxint(struct uart_dev_s *dev, bool enable)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;

  if (enable)
    {
      modifyreg32(priv->base + CH32V307_USART_CTLR1_OFFSET,
                  0, USART_CTLR1_RXNEIE);
    }
  else
    {
      modifyreg32(priv->base + CH32V307_USART_CTLR1_OFFSET,
                  USART_CTLR1_RXNEIE, 0);
    }
}

static bool ch32v307_uart_rxavailable(struct uart_dev_s *dev)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;
  return (uart_getreg(priv, CH32V307_USART_STATR_OFFSET) &
          USART_STATR_RXNE) != 0;
}

static void ch32v307_uart_send(struct uart_dev_s *dev, int ch)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;
  uart_putreg(priv, CH32V307_USART_DATAR_OFFSET, (uint32_t)ch);
}

static void ch32v307_uart_txint(struct uart_dev_s *dev, bool enable)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;

  if (enable)
    {
      modifyreg32(priv->base + CH32V307_USART_CTLR1_OFFSET,
                  0, USART_CTLR1_TXEIE);

      /* Kick TX if TXE is already set */

      if (uart_getreg(priv, CH32V307_USART_STATR_OFFSET) & USART_STATR_TXE)
        {
          uart_xmitchars(dev);
        }
    }
  else
    {
      modifyreg32(priv->base + CH32V307_USART_CTLR1_OFFSET,
                  USART_CTLR1_TXEIE, 0);
    }
}

static bool ch32v307_uart_txready(struct uart_dev_s *dev)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;
  return (uart_getreg(priv, CH32V307_USART_STATR_OFFSET) &
          USART_STATR_TXE) != 0;
}

static bool ch32v307_uart_txempty(struct uart_dev_s *dev)
{
  struct ch32v307_uart_s *priv = (struct ch32v307_uart_s *)dev->priv;
  return (uart_getreg(priv, CH32V307_USART_STATR_OFFSET) &
          USART_STATR_TC) != 0;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: ch32v307_lowsetup
 *
 * Description:
 *   Minimal polled UART setup for early boot messages (before OS starts).
 *   Called from __ch32v307_start() before nx_start().
 ****************************************************************************/

void ch32v307_lowsetup(void)
{
  /* Enable USART1 + GPIOA clocks */

  modifyreg32(CH32V307_RCC_APB2PCENR, 0,
              RCC_APB2PCENR_USART1EN | RCC_APB2PCENR_IOPAEN);

  /* PA9 TX: AF push-pull 50MHz */

  modifyreg32(CH32V307_GPIOA_BASE + 0x04, (0xf << 4), (0xb << 4));

  /* PA10 RX: floating input */

  modifyreg32(CH32V307_GPIOA_BASE + 0x04, (0xf << 8), (0x4 << 8));

  /* Set baud rate (use PCLK2 for USART1) */

  uint32_t divider = (CH32V307_PCLK2_FREQ + (CONSOLE_BAUD / 2)) /
                      CONSOLE_BAUD;
  putreg32(divider, CONSOLE_BASE + CH32V307_USART_BRR_OFFSET);

  /* 8N1, enable USART + TX + RX */

  putreg32(0, CONSOLE_BASE + CH32V307_USART_CTLR2_OFFSET);
  putreg32(0, CONSOLE_BASE + CH32V307_USART_CTLR3_OFFSET);
  putreg32(USART_CTLR1_UE | USART_CTLR1_TE | USART_CTLR1_RE,
           CONSOLE_BASE + CH32V307_USART_CTLR1_OFFSET);
}

/****************************************************************************
 * Name: up_putc / up_getc
 *
 * Description:
 *   Polled character I/O for early boot and crash output.
 ****************************************************************************/

void up_putc(int ch)
{
  /* Wait for TXE */

  while (!(getreg32(CONSOLE_BASE + CH32V307_USART_STATR_OFFSET) &
           USART_STATR_TXE))
    {
    }

  putreg32((uint32_t)ch, CONSOLE_BASE + CH32V307_USART_DATAR_OFFSET);

  /* Wait for TC (transmission complete) */

  while (!(getreg32(CONSOLE_BASE + CH32V307_USART_STATR_OFFSET) &
           USART_STATR_TC))
    {
    }
}

/****************************************************************************
 * Name: riscv_earlyserialinit / riscv_serialinit
 *
 * Description:
 *   NuttX serial subsystem initialization hooks.
 ****************************************************************************/

void riscv_earlyserialinit(void)
{
  /* lowsetup already done in __ch32v307_start */
}

void riscv_serialinit(void)
{
  uart_register("/dev/console", &g_usart1_dev);
  uart_register("/dev/ttyS0", &g_usart1_dev);
}
