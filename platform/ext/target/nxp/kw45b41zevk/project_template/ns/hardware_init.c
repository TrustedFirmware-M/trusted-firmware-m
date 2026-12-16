/*
 * Copyright 2025-2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "pin_mux.h"
#include "clock_config.h"

#include "board.h"
void BOARD_InitHardware(void)
{
}

void SystemInit(void)
{
    BOARD_InitHardware();
}
