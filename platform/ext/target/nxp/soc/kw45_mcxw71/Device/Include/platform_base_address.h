/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 * Copyright 2019-2021, 2025-2026 NXP
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * \file platform_base_address.h
 * \brief This file defines all the peripheral base addresses for platform.
 */

#ifndef __PLATFORM_BASE_ADDRESS_H__
#define __PLATFORM_BASE_ADDRESS_H__

#include "platform_regs.h"           /* Platform registers */
#include "fsl_device_registers.h"

/* Internal Flash memory */
#define FLASH0_BASE_S                 (0x10000000)
#define FLASH0_BASE_NS                (0x00000000)

#define FLASH0_SIZE                   (FLASH_TOTAL_SIZE)  /* 1 MB */
#define FLASH0_SECTOR_SIZE            (8*1024)     /* Erase command is executed on sector (8K-byte) */
#define FLASH0_PAGE_SIZE              (128)  /* Page (128 bytes) basis, or word basis. */
#define FLASH0_PROGRAM_UNIT           (16)         /* Minimum write size */

#if (defined(__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE & 0x2))
#define LPUART_BASE                     LPUART1_NS
#else
#define LPUART_BASE                     LPUART1
#endif

#endif  /* __PLATFORM_BASE_ADDRESS_H__ */
