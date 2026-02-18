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
 * boards/risc-v/ch32v307/ch32v307-evt/src/ch32v307_bringup.c
 *
 * Board-level initialization for CH32V307V-EVT-R1.
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <sys/mount.h>
#include <nuttx/board.h>

#include <sys/mount.h>
#include <syslog.h>

#include "ch32v307.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: ch32v307_board_initialize
 *
 * Description:
 *   Early board initialization. Called before OS starts.
 *   Configure LEDs, buttons, and any hardware that needs to be
 *   ready before the scheduler runs.
 *
 *   EVT-R1 has:
 *     - LED1 on PE11 (active low)
 *     - LED2 on PE12 (active low)
 *     - User button on PA0
 *     - Reset button
 ****************************************************************************/

void ch32v307_board_initialize(void)
{
  /* Enable GPIOE clock for LEDs */

  modifyreg32(CH32V307_RCC_APB2PCENR, 0, RCC_APB2PCENR_IOPEEN);

  /* Configure PE11, PE12 as push-pull output 2MHz.
   * GPIO CRH for pins 8-15.
   * Pin 11: bits [15:12] = MODE=10(2MHz) CNF=00(push-pull) = 0x2
   * Pin 12: bits [19:16] = same = 0x2
   */

  modifyreg32(CH32V307_GPIOE_BASE + 0x04,  /* CRH */
              (0xf << 12) | (0xf << 16),     /* clear pin 11,12 */
              (0x2 << 12) | (0x2 << 16));    /* 2MHz push-pull */

  /* Turn LEDs off (active low: set pins high) */

  modifyreg32(CH32V307_GPIOE_BASE + 0x10,  /* BSHR (bit set/reset) */
              0,
              (1 << 11) | (1 << 12));        /* Set PE11, PE12 high */
}

/****************************************************************************
 * Name: board_app_initialize
 *
 * Description:
 *   Called from NSH or application init. Mounts filesystems,
 *   registers device drivers, etc.
 ****************************************************************************/

#ifdef CONFIG_BOARDCTL
int board_app_initialize(uintptr_t arg)
{
#ifdef CONFIG_FS_PROCFS
  int ret;

  ret = mount(NULL, "/proc", "procfs", 0, NULL);
  if (ret < 0)
    {
      syslog(LOG_ERR, "ERROR: Failed to mount procfs: %d\n", ret);
    }
#endif

  return OK;
}
#endif

/****************************************************************************
 * Name: board_late_initialize
 *
 * Description:
 *   Called after OS is fully initialized but before applications start.
 *   Good place for non-critical driver registration.
 ****************************************************************************/

#ifdef CONFIG_BOARD_LATE_INITIALIZE
void board_late_initialize(void)
{
  /* Future: register SPI, I2C, Ethernet, USB drivers here */
}
#endif
