/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 * Copyright 2025-2026 NXP
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __FLASH_LAYOUT_H__
#define __FLASH_LAYOUT_H__

/* Flash layout on frdmmcxl255 without BL2:
 *
 * 0x0000_0000 Primary image area (280 KB):
 *    0x0000_0000 Secure     image primary (144 KB)
 *    0x0002_4000 Non-secure image primary (136 KB)
 * Reserved area:
 * 0xXXXX_XXXX Secure Binary tail Area (8 KB), if SB is used.
 * 0xXXXX_XXXX Protected Storage Area (16 KB)
 * 0xXXXX_XXXX Internal Trusted Storage Area (16 KB)
 * 0xXXXX_XXXX NV counters area (16 KB)
 * 0xXXXX_XXXX Unused
 */

/* This header file is included from linker scatter file as well, where only a
 * limited C constructs are allowed. Therefore it is not possible to include
 * here the platform_base_address.h to access flash related defines. To resolve
 * this some of the values are redefined here with different names, these are
 * marked with comment.
 */

/* Size of a Secure and of a Non-secure image */
#if defined(MCU_SDK_REGRESSION)
#define FLASH_S_PARTITION_SIZE              (160 * 1024)       /* S partition: 160 KB : (0x28000)  */
#ifdef MCXL255_cm33_SERIES
#define FLASH_NS_PARTITION_SIZE             (136 * 1024)       /* NS partition: 136 KB : (0x22000)  */
#elif defined(MCXL254_cm33_SERIES)
#define FLASH_NS_PARTITION_SIZE             (64 * 1024)       /* NS partition: 64 KB : (0x10000)  */
#endif
#else
#define FLASH_S_PARTITION_SIZE              (144 * 1024)       /* S partition: 144 KB : (0x24000)  */
#ifdef MCXL255_cm33_SERIES
#define FLASH_NS_PARTITION_SIZE             (136 * 1024)       /* NS partition: 136 KB : (0x22000)  */
#elif defined(MCXL254_cm33_SERIES)
#define FLASH_NS_PARTITION_SIZE             (64 * 1024)       /* NS partition: 64 KB : (0x10000)  */
#endif
#endif

/* Sector size of flash hardware (erase/program) */
#define FLASH_AREA_IMAGE_SECTOR_SIZE        (8*1024)           /* 8 KB flash erase granularity */
#define FLASH_AREA_PROGRAM_SIZE             (128U)             /* 128 B page size */
#define FLASH_AREA_IMAGE_PHRASE_SIZE        (16U)              /* 16 B for write */

#ifdef MCXL255_cm33_SERIES
#define FLASH_TOTAL_SIZE   (1 * 512 * 1024)    /* 512 KB flash */
#elif defined(MCXL254_cm33_SERIES)
#define FLASH_TOTAL_SIZE   (1 * 256 * 1024)    /* 256 KB flash */
#endif

#define FLASH_RESERVED_CMPA_REGION  (1 * 8 * 1024) /* Reserved for CMPA region */
#define FLASH_RESERVED_SI_REGION    (13 * 8 * 1024) /* Reserved for Secure Installer region (104 KB) */

/* Flash layout info for BL2 bootloader */
#define FLASH_BASE_ADDRESS                  (0x00000000)
#define FLASH_BASE_S                        (0x10000000)

#ifdef SB_FILE /* Use signed Secure Binary (SB) image */
#define FLASH_SB_TAIL   0x2000 /* 8 KB */
#else
#define FLASH_SB_TAIL   0x0 /* 0 KB */
#endif

/* Secure + Non-secure image primary slot */
#define FLASH_AREA_0_ID            (1)
#define FLASH_AREA_0_OFFSET        (0x0)
#define FLASH_AREA_0_SIZE          (FLASH_S_PARTITION_SIZE + \
                                    FLASH_NS_PARTITION_SIZE + \
                                    FLASH_SB_TAIL)

/* Not used */
#define FLASH_AREA_SCRATCH_ID      (FLASH_AREA_0_ID + 1)
#define FLASH_AREA_SCRATCH_OFFSET  (FLASH_AREA_0_OFFSET + FLASH_AREA_0_SIZE)
#define FLASH_AREA_SCRATCH_SIZE    (0)

/* Protected Storage (PS) Service definitions */
#define FLASH_PS_AREA_OFFSET            (FLASH_AREA_SCRATCH_OFFSET + \
                                         FLASH_AREA_SCRATCH_SIZE)
#define FLASH_PS_AREA_SIZE              (0x4000) /* 16 KB */

/* Internal Trusted Storage (ITS) Service definitions */
#define FLASH_ITS_AREA_OFFSET           (FLASH_PS_AREA_OFFSET + \
                                         FLASH_PS_AREA_SIZE)
#define FLASH_ITS_AREA_SIZE             (0x4000) /* 16 KB */

/* OTP_definitions */
#define FLASH_OTP_NV_COUNTERS_AREA_OFFSET (FLASH_ITS_AREA_OFFSET + \
                                           FLASH_ITS_AREA_SIZE)
#define FLASH_OTP_NV_COUNTERS_AREA_SIZE   (FLASH_AREA_IMAGE_SECTOR_SIZE * 2)
#define FLASH_OTP_NV_COUNTERS_SECTOR_SIZE FLASH_AREA_IMAGE_SECTOR_SIZE

/* Offset and size definition in flash area used by assemble.py */
#define SECURE_IMAGE_OFFSET             (0x0)
#define SECURE_IMAGE_MAX_SIZE           FLASH_S_PARTITION_SIZE

#define NON_SECURE_IMAGE_OFFSET         (SECURE_IMAGE_OFFSET + \
                                         SECURE_IMAGE_MAX_SIZE)
#define NON_SECURE_IMAGE_MAX_SIZE       FLASH_NS_PARTITION_SIZE

/* Flash device name used by BL2
 * Name is defined in flash driver file: Driver_mflash.c
 */
#define FLASH_DEV_NAME                  Driver_FLASH0

#ifdef USE_NAND_FLASH_INTERFACE
/* Smallest flash programmable unit in bytes, flash writes in pages, less wear */
#define TFM_HAL_FLASH_PROGRAM_UNIT      FLASH_AREA_PROGRAM_SIZE
#else
/* Smallest flash programmable unit in bytes, produces smalled ram footprint */
#define TFM_HAL_FLASH_PROGRAM_UNIT      FLASH_AREA_IMAGE_PHRASE_SIZE
#endif

/* Protected Storage (PS) Service definitions
 * Note: Further documentation of these definitions can be found in the
 * TF-M PS Integration Guide.
 */
#define TFM_HAL_PS_FLASH_DRIVER Driver_FLASH0

/* In this target the CMSIS driver requires only the offset from the base
 * address instead of the full memory address.
 */
/* Base address of dedicated flash area for PS */
#define TFM_HAL_PS_FLASH_AREA_ADDR      (FLASH_PS_AREA_OFFSET)
/* Size of dedicated flash area for PS */
#define TFM_HAL_PS_FLASH_AREA_SIZE      FLASH_PS_AREA_SIZE
#define PS_RAM_FS_SIZE                  TFM_HAL_PS_FLASH_AREA_SIZE
/* Number of physical erase sectors per logical FS block */
#define TFM_HAL_PS_SECTORS_PER_BLOCK    1

/* Smallest flash programmable unit in bytes */
#define TFM_HAL_PS_PROGRAM_UNIT         TFM_HAL_FLASH_PROGRAM_UNIT
/* Size of the PS buffer used for NAND-style (page) writes */
#define PS_FLASH_NAND_BUF_SIZE          (FLASH_AREA_IMAGE_SECTOR_SIZE * \
                                        TFM_HAL_PS_SECTORS_PER_BLOCK)

/* Internal Trusted Storage (ITS) Service definitions
 * Note: Further documentation of these definitions can be found in the
 * TF-M ITS Integration Guide. The ITS should be in the internal flash, but is
 * allocated in the external flash just for development platforms that don't
 * have internal flash available.
 */
#define TFM_HAL_ITS_FLASH_DRIVER Driver_FLASH0

/* In this target the CMSIS driver requires the full memory address
 */
/* Base address of dedicated flash area for ITS */
#define TFM_HAL_ITS_FLASH_AREA_ADDR    (FLASH_ITS_AREA_OFFSET)
/* Size of dedicated flash area for ITS */
#define TFM_HAL_ITS_FLASH_AREA_SIZE    FLASH_ITS_AREA_SIZE
#define ITS_RAM_FS_SIZE                TFM_HAL_ITS_FLASH_AREA_SIZE
/* Number of physical erase sectors per logical FS block */
#define TFM_HAL_ITS_SECTORS_PER_BLOCK   1

/* Smallest flash programmable unit in bytes */
#define TFM_HAL_ITS_PROGRAM_UNIT        TFM_HAL_FLASH_PROGRAM_UNIT

#define ITS_FLASH_NAND_BUF_SIZE        (FLASH_AREA_IMAGE_SECTOR_SIZE * \
                                        TFM_HAL_ITS_SECTORS_PER_BLOCK)

/* OTP / NV counter definitions */
#define TFM_OTP_NV_COUNTERS_AREA_SIZE   (FLASH_OTP_NV_COUNTERS_AREA_SIZE / 2)
#define TFM_OTP_NV_COUNTERS_AREA_ADDR   (FLASH_OTP_NV_COUNTERS_AREA_OFFSET)
#define TFM_OTP_NV_COUNTERS_SECTOR_SIZE FLASH_OTP_NV_COUNTERS_SECTOR_SIZE
#define TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR (TFM_OTP_NV_COUNTERS_AREA_ADDR + \
                                              TFM_OTP_NV_COUNTERS_AREA_SIZE)

/* Use Flash memory to store Code data */
#define S_ROM_ALIAS_BASE        (0x10000000)
#define NS_ROM_ALIAS_BASE       (0x00000000)

/* Use SRAM (RAMA and RAMB) to store RW data */
#define S_RAM_ALIAS_BASE        (0x38000000)
#define NS_RAM_ALIAS_BASE       (0x28000000)

#define RESERVED_RAM_SIZE       (0x00002000)  /* Reserved RAM A0: 8 KB 32-bit RAM with ECC (ERM used for capturing memory ECC error information) */
#define RESERVED_RAM_PKC_SIZE   (0x00002000)  /* Reserved RAM B3 + B4: 4 KB + 4 KB PKC SRAM */

#define TOTAL_ROM_SIZE      FLASH_TOTAL_SIZE

#ifdef MCXL255_cm33_SERIES
/* Total RAM is 128 KB */
#define TOTAL_RAM_SIZE      (0x00020000 - RESERVED_RAM_SIZE - RESERVED_RAM_PKC_SIZE)  /* (128 - 8 - 8) KB RAM for data, without code SRAM */
#elif defined(MCXL254_cm33_SERIES)
/* Total RAM is 64 KB */
#define TOTAL_RAM_SIZE      (0x00010000)                       /* 64 KB RAM for data, ECC is disabled */
#endif

/* NXP NS Storage area - dedicated flash region for NS application data access via IOCTL.
 * This region is placed at the end of flash and is accessible from NS world
 * through the TF-M platform IOCTL service (tfm_platform_flash_erase / tfm_platform_flash_program).
 * Guard with NXP_NS_STORAGE to allow opt-in per application build.
 */
#ifdef NXP_NS_STORAGE
#define NXP_FLASH_NS_STORAGE_SIZE   (2 * 8 * 1024)
#define NXP_FLASH_NS_STORAGE_OFFSET (NS_ROM_ALIAS_BASE + FLASH_TOTAL_SIZE - FLASH_RESERVED_CMPA_REGION - \
                                     FLASH_RESERVED_SI_REGION - NXP_FLASH_NS_STORAGE_SIZE)
#endif /* NXP_NS_STORAGE */

#endif /* __FLASH_LAYOUT_H__ */
