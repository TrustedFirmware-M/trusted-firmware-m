/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/*${header:start}*/
#include "pin_mux.h"
#include "board.h"
/*${header:end}*/

/*${function:start}*/
/* Called from SystemInit(), before the C runtime initializes .data and .bss,
 * so only hardware registers are configured here. BL2 keeps the reset core
 * clock; the secure image sets up the boot clocks.
 */
void BOARD_InitHardware(void)
{
    /* Debug UART (LPUART1) used by the BL2 log output */
    BOARD_InitBootPins();
    CLOCK_SetIpSrc(kCLOCK_Lpuart1, kCLOCK_IpSrcFro192M);
    CLOCK_SetIpSrcDiv(kCLOCK_Lpuart1, 0U);
}

void SystemInitHook(void)
{
    extern void *__VECTOR_TABLE[];
    SCB->VTOR = (uint32_t) & (__VECTOR_TABLE[0]);

    /* Board specific HW init */
    BOARD_InitHardware();
}
/*${function:end}*/
