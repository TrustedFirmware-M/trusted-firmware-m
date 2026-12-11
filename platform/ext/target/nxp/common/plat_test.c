/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 * Copyright 2019-2020, 2025-2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_plat_defs.h"
#include "tfm_plat_test.h"
#include "device_definition.h"
#include "tfm_peripherals_def.h"

#if defined(FSL_FEATURE_SOC_CTIMER_COUNT) && (FSL_FEATURE_SOC_CTIMER_COUNT > 0)
#define TIMER_RELOAD_VALUE          (CTIMER_CLK_FREQ * 1) /* 1 sec */
#endif

#if (__ARM_FEATURE_CMSE & 0x2) /* Secure */

#if defined(TFM_PARTITION_SLIH_TEST) || defined(TFM_PARTITION_FLIH_TEST)

extern void TFM_TIMER0_IRQ_Handler(void); /* Implemented in secure_fw\core\tfm_secure_irq_handlers.inc */

#if defined(FSL_FEATURE_SOC_CTIMER_COUNT) && (FSL_FEATURE_SOC_CTIMER_COUNT > 0)
void CTIMER_IRQ_HANDLER(void)
{
    uint32_t int_stat = CTIMER_GetStatusFlags(CTIMER); /* Get Interrupt status flags */

    /* Clear the status flags that were set */
    CTIMER_ClearStatusFlags(CTIMER, int_stat);

    TFM_TIMER0_IRQ_Handler(); /* Call the TFM handler. */
}

#endif
void tfm_plat_test_secure_timer_clear_intr(void)
{
#if defined(FSL_FEATURE_SOC_CTIMER_COUNT) && (FSL_FEATURE_SOC_CTIMER_COUNT > 0)
    uint32_t int_stat = CTIMER_GetStatusFlags(CTIMER); /* Get Interrupt status flags */

    /* Clear the status flags that were set */
    CTIMER_ClearStatusFlags(CTIMER, int_stat);
#endif
}

void tfm_plat_test_secure_timer_start(void)
{
#if defined(FSL_FEATURE_SOC_CTIMER_COUNT) && (FSL_FEATURE_SOC_CTIMER_COUNT > 0)
    /* Match Configuration */
    ctimer_match_config_t matchConfig;
    ctimer_config_t config;

#if defined(CPU_LPC55S36JBD100)
    /* Use 12 MHz clock for some of the Ctimer */
    CLOCK_SetClkDiv(kCLOCK_DivCtimer2Clk, 0u, false);
    CLOCK_SetClkDiv(kCLOCK_DivCtimer2Clk, 1u, true);
#endif

/* MCXN94x devices and MCXN236 */
#if defined(MCXN246_SERIES)             || defined(MCXN246T_SERIES)             || \
    defined(MCXN247_SERIES)             || defined(MCXN247T_SERIES)             || \
    defined(MCXN526_cm33_core0_SERIES)  || defined(MCXN526T_cm33_core0_SERIES)  || \
    defined(MCXN527_cm33_core0_SERIES)  || defined(MCXN527T_cm33_core0_SERIES)  || \
    defined(MCXN536_cm33_core0_SERIES)  || defined(MCXN536T_cm33_core0_SERIES)  || \
    defined(MCXN537_cm33_core0_SERIES)  || defined(MCXN537T_cm33_core0_SERIES)  || \
    defined(MCXN546_cm33_core0_SERIES)  || defined(MCXN546T_cm33_core0_SERIES)  || \
    defined(MCXN547_cm33_core0_SERIES)  || defined(MCXN547T_cm33_core0_SERIES)  || \
    defined(MCXN556S_cm33_core0_SERIES) || defined(MCXN556T_cm33_core0_SERIES)  || \
    defined(MCXN557S_cm33_core0_SERIES) || defined(MCXN557T_cm33_core0_SERIES)  || \
    defined(MCXN946_cm33_core0_SERIES)  || defined(MCXN946T_cm33_core0_SERIES)  || \
    defined(MCXN947_cm33_core0_SERIES)  || defined(MCXN947T_cm33_core0_SERIES)  || \
    defined(CPU_MCXN236VDF)
    CLOCK_SetClkDiv(CTIMER_CLK_DIVIDE, 1u);
#endif

#if defined(MCXA577_SERIES)
    CLOCK_SetClockDiv(CTIMER_CLK_DIVIDE, 1u);
#endif

    CLOCK_AttachClk(CTIMER_CLK_ATTACH);

    CTIMER_GetDefaultConfig(&config);
    CTIMER_Init(CTIMER, &config);

    /* Initializes the configure structure. */
    memset(&matchConfig, 0, sizeof(matchConfig));
    matchConfig.enableCounterReset = true;
    matchConfig.enableCounterStop  = false;
    matchConfig.matchValue        = TIMER_RELOAD_VALUE;
    matchConfig.enableInterrupt    = true;
    CTIMER_SetupMatch(CTIMER, kCTIMER_Match_0, &matchConfig);

    CTIMER_StartTimer(CTIMER);
#endif
}

void tfm_plat_test_secure_timer_stop(void)
{
#if defined(FSL_FEATURE_SOC_CTIMER_COUNT) && (FSL_FEATURE_SOC_CTIMER_COUNT > 0)
    CTIMER_Deinit(CTIMER);
#endif
}

#endif /* (TFM_PARTITION_SLIH_TEST || TFM_PARTITION_FLIH_TEST) */

#else

#if defined(FSL_FEATURE_SOC_CTIMER_COUNT) && (FSL_FEATURE_SOC_CTIMER_COUNT > 0)
void CTIMER_NS_IRQ_HANDLER(void)
{
    uint32_t int_stat = CTIMER_GetStatusFlags(CTIMER_NS); /* Get Interrupt status flags */

    /* Clear the status flags that were set */
    CTIMER_ClearStatusFlags(CTIMER_NS, int_stat);
}
#endif

void tfm_plat_test_non_secure_timer_start(void)
{
#if defined(FSL_FEATURE_SOC_CTIMER_COUNT) && (FSL_FEATURE_SOC_CTIMER_COUNT > 0)
    /* Match Configuration */
    ctimer_match_config_t matchConfig;
    ctimer_config_t config;

/* MCXN94x devices */
#if defined(MCXN246_SERIES)             || defined(MCXN246T_SERIES)             || \
    defined(MCXN247_SERIES)             || defined(MCXN247T_SERIES)             || \
    defined(MCXN526_cm33_core0_SERIES)  || defined(MCXN526T_cm33_core0_SERIES)  || \
    defined(MCXN527_cm33_core0_SERIES)  || defined(MCXN527T_cm33_core0_SERIES)  || \
    defined(MCXN536_cm33_core0_SERIES)  || defined(MCXN536T_cm33_core0_SERIES)  || \
    defined(MCXN537_cm33_core0_SERIES)  || defined(MCXN537T_cm33_core0_SERIES)  || \
    defined(MCXN546_cm33_core0_SERIES)  || defined(MCXN546T_cm33_core0_SERIES)  || \
    defined(MCXN547_cm33_core0_SERIES)  || defined(MCXN547T_cm33_core0_SERIES)  || \
    defined(MCXN556S_cm33_core0_SERIES) || defined(MCXN556T_cm33_core0_SERIES)  || \
    defined(MCXN557S_cm33_core0_SERIES) || defined(MCXN557T_cm33_core0_SERIES)  || \
    defined(MCXN946_cm33_core0_SERIES)  || defined(MCXN946T_cm33_core0_SERIES)  || \
    defined(MCXN947_cm33_core0_SERIES)  || defined(MCXN947T_cm33_core0_SERIES)
    CLOCK_SetClkDiv(CTIMER_NS_CLK_DIVIDE, 1u);
#endif

#if defined(MCXA577_SERIES)
    CLOCK_SetClockDiv(CTIMER_NS_CLK_DIVIDE, 1u);
#endif

    /* Use 12 MHz clock for some of the Ctimer */
    CLOCK_AttachClk(CTIMER_NS_CLK_ATTACH);

    CTIMER_GetDefaultConfig(&config);
    CTIMER_Init(CTIMER_NS, &config);

    /* Initializes the configure structure. */
    memset(&matchConfig, 0, sizeof(matchConfig));
    matchConfig.enableCounterReset = true;
    matchConfig.enableCounterStop  = true;
    matchConfig.matchValue         = TIMER_RELOAD_VALUE;
    matchConfig.enableInterrupt    = true;
    CTIMER_SetupMatch(CTIMER_NS, kCTIMER_Match_0, &matchConfig);

    CTIMER_StartTimer(CTIMER_NS);
#endif
}

void tfm_plat_test_non_secure_timer_stop(void)
{
#if defined(FSL_FEATURE_SOC_CTIMER_COUNT) && (FSL_FEATURE_SOC_CTIMER_COUNT > 0)
    CTIMER_Deinit(CTIMER_NS);
#endif
}

#endif /* (__ARM_FEATURE_CMSE & 0x2) */
