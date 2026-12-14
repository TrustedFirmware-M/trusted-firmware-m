/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 * Copyright 2025-2026 NXP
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
#define FLASH0_SECTOR_SIZE      (FLASH_AREA_IMAGE_SECTOR_SIZE)  /* Erase command is executed on sector (8K-byte), or whole chip */
#define FLASH0_PAGE_SIZE        (FLASH_AREA_PROGRAM_SIZE)       /* Page (128 bytes) basis, or word basis. */
#define FLASH0_PROGRAM_UNIT     (FLASH0_PAGE_SIZE)       	/* Minimum write size. RM mentions this as 16 bytes but ROM API's need the writes to be aligned to page size*/


#define LPUART_BASE                    LPUART4

#endif  /* __PLATFORM_BASE_ADDRESS_H__ */
