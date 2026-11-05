/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __FLASH_LAYOUT_H__
#define __FLASH_LAYOUT_H__

/* This header file is included from linker scatter file as well, where only a
 * limited C constructs are allowed. Therefore it is not possible to include
 * here the platform_retarget.h to access flash related defines. To resolve this
 * some of the values are redefined here with different names, these are marked
 * with comment.
 */

/* Flash layout for stm32h5f5j_dk (same layout for both boot flows):
 *
 * 0x0000_0000 OEMiROT (256 KB, unused when TF-M boots directly)
 * 0x0004_0000 Secure image     primary slot (256 KB)
 * 0x0008_0000 Non-secure image primary slot (1024 KB)
 * 0x0018_0000 OTP / NV counters (16 KB)
 * 0x0018_4000 NV counters area (16 KB)
 * 0x0018_8000 Internal Trusted Storage Area (16 KB)
 * 0x0018_C000 Secure Storage Area (16 KB)
 * 0x0019_0000 Non-secure application data (448 KB)
 * 0x0020_0000 Secure image     secondary slot (256 KB)
 * 0x0024_0000 Non-secure image secondary slot (1024 KB)
 * 0x0034_0000 Non-secure data (768 KB)
 *
 * TF-M BL2 is not used. By default TF-M boots directly from SECBOOTADD at the
 * Secure image. With STM32H5_OEMIROT_BOOT, ST's OEMiROT (the MCUboot-based
 * root of trust from STM32CubeH5) boots the combined S+NS image and owns image
 * authentication, installation and rollback in overwrite-only mode, so there
 * is no scratch area. Each image keeps room for the OEMiROT image header in
 * both flows.
 */

/* Flash layout info for OEMiROT bootloader */
#define FLASH_AREA_IMAGE_SECTOR_SIZE    (0x2000)     /* 8 KB */
#define FLASH_AREA_WRP_GROUP_SIZE       (0x8000)     /* 32 KB */
#define FLASH_B_SIZE                    (0x200000)   /* 2 MBytes */
#define FLASH_TOTAL_SIZE                (FLASH_B_SIZE + FLASH_B_SIZE) /* 4 MBytes */
#define FLASH_BASE_ADDRESS              (0x0c000000) /* same as FLASH0_BASE_S */
#define FLASH_NS_BASE_ADDRESS           (0x08000000) /* same as FLASH0_BASE_NS */
#define OEMIROT_IMAGE_HEADER_SIZE       (0x400)      /* OEMiROT image header size */

/* Offset and size definitions of the flash partitions that are handled by the
 * bootloader. OEMiROT installs the assembled S+NS image into the secondary
 * combined slot before swapping it into the primary one.
 */

/* area for OEMiROT code protected by hdp */
#define FLASH_AREA_BL2_OFFSET           (0x0)
#define FLASH_AREA_BL2_SIZE             (0x40000) /* 256 KB */
/* HDP area end at this address */
#define FLASH_BL2_HDP_END               (FLASH_AREA_BL2_OFFSET + FLASH_AREA_BL2_SIZE - 1)
/* control area for OEMiROT code protected by hdp */
#if ((FLASH_AREA_BL2_OFFSET + FLASH_AREA_BL2_SIZE) % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "HDP area must be aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* ((FLASH_AREA_BL2_OFFSET + FLASH_AREA_BL2_SIZE) % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */

/* control area under WRP group protection */
#if (FLASH_AREA_BL2_OFFSET % FLASH_AREA_WRP_GROUP_SIZE) != 0
#error "FLASH_AREA_BL2_OFFSET not aligned on FLASH_AREA_WRP_GROUP_SIZE"
#endif /* (FLASH_AREA_BL2_OFFSET % FLASH_AREA_WRP_GROUP_SIZE) != 0 */
#if ((FLASH_AREA_BL2_OFFSET + FLASH_AREA_BL2_SIZE) % FLASH_AREA_WRP_GROUP_SIZE) != 0
#error "(FLASH_AREA_BL2_OFFSET + FLASH_AREA_BL2_SIZE) not aligned on FLASH_AREA_WRP_GROUP_SIZE"
#endif /* ((FLASH_AREA_BL2_OFFSET + FLASH_AREA_BL2_SIZE) % FLASH_AREA_WRP_GROUP_SIZE) != 0 */

/* area for OEMiROT code not protected by hdp */
#define FLASH_AREA_BL2_NOHDP_OFFSET     (FLASH_AREA_BL2_OFFSET + FLASH_AREA_BL2_SIZE)
#define FLASH_AREA_BL2_NOHDP_SIZE       (0x0)

#define FLASH_S_PARTITION_SIZE          (0x40000)  /* 256 KB for S partition */
#define FLASH_NS_PARTITION_SIZE         (0x100000) /* 1024 KB for NS partition */
#define FLASH_PARTITION_SIZE            (FLASH_S_PARTITION_SIZE + FLASH_NS_PARTITION_SIZE)

#if (FLASH_S_PARTITION_SIZE > FLASH_NS_PARTITION_SIZE)
#define FLASH_MAX_PARTITION_SIZE        FLASH_S_PARTITION_SIZE
#else
#define FLASH_MAX_PARTITION_SIZE        FLASH_NS_PARTITION_SIZE
#endif

/* Secure image primary slot */
#define FLASH_AREA_0_ID                 (1)
#define FLASH_AREA_0_DEVICE_ID          (0)
#define FLASH_AREA_0_OFFSET             (FLASH_AREA_BL2_NOHDP_OFFSET)
/* Control Secure image primary slot */
#if (FLASH_AREA_0_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "FLASH_AREA_0_OFFSET not aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* (FLASH_AREA_0_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */
#define FLASH_AREA_0_SIZE               (FLASH_S_PARTITION_SIZE)

/* Non-secure image primary slot */
#define FLASH_AREA_1_ID                 (FLASH_AREA_0_ID + 1)
#define FLASH_AREA_1_DEVICE_ID          (FLASH_AREA_0_DEVICE_ID)
#define FLASH_AREA_1_OFFSET             (FLASH_AREA_0_OFFSET + FLASH_AREA_0_SIZE)
/* Control Non-secure image primary slot */
#if (FLASH_AREA_1_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "FLASH_AREA_1_OFFSET not aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* (FLASH_AREA_1_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */
#define FLASH_AREA_1_SIZE               (FLASH_NS_PARTITION_SIZE)

#define FLASH_AREA_BEGIN_OFFSET         (FLASH_AREA_0_OFFSET)
#define FLASH_AREA_END_OFFSET           (FLASH_AREA_1_OFFSET + FLASH_AREA_1_SIZE)

/* OTP / Non Volatile Counters definitions */
#define FLASH_OTP_NV_COUNTERS_SECTOR_SIZE   (FLASH_AREA_IMAGE_SECTOR_SIZE)
#define FLASH_OTP_NV_COUNTERS_AREA_OFFSET   (FLASH_AREA_END_OFFSET)
#define FLASH_OTP_NV_COUNTERS_AREA_SIZE     (FLASH_OTP_NV_COUNTERS_SECTOR_SIZE + \
                                             FLASH_OTP_NV_COUNTERS_SECTOR_SIZE)
/* control OTP / Non Volatile Counters definitions */
#if (FLASH_OTP_NV_COUNTERS_AREA_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "FLASH_OTP_NV_COUNTERS_AREA_OFFSET not aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* (FLASH_OTP_NV_COUNTERS_AREA_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */

/* Non Volatile Counters definitions */
#define FLASH_NV_COUNTERS_AREA_OFFSET   (FLASH_OTP_NV_COUNTERS_AREA_OFFSET + \
                                         FLASH_OTP_NV_COUNTERS_AREA_SIZE)
#define FLASH_NV_COUNTERS_AREA_SIZE     (FLASH_AREA_IMAGE_SECTOR_SIZE + \
                                         FLASH_AREA_IMAGE_SECTOR_SIZE)
/* Control Non Volatile Counters definitions */
#if (FLASH_NV_COUNTERS_AREA_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "FLASH_NV_COUNTERS_AREA_OFFSET not aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* (FLASH_NV_COUNTERS_AREA_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */

/* Internal Trusted Storage (ITS) Service definitions */
#define FLASH_ITS_AREA_OFFSET           (FLASH_NV_COUNTERS_AREA_OFFSET + \
                                         FLASH_NV_COUNTERS_AREA_SIZE)
#define FLASH_ITS_AREA_SIZE             (FLASH_AREA_IMAGE_SECTOR_SIZE + \
                                         FLASH_AREA_IMAGE_SECTOR_SIZE)

/* Control Internal Trusted Storage (ITS) Service definitions */
#if (FLASH_ITS_AREA_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "FLASH_ITS_AREA_OFFSET not aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* (FLASH_ITS_AREA_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */

/* Secure Storage (PS) Service definitions */
#define FLASH_PS_AREA_OFFSET            (FLASH_ITS_AREA_OFFSET + \
                                         FLASH_ITS_AREA_SIZE)
#define FLASH_PS_AREA_SIZE              (FLASH_AREA_IMAGE_SECTOR_SIZE + \
                                         FLASH_AREA_IMAGE_SECTOR_SIZE)

/* Control Secure Storage (PS) Service definitions */
#if (FLASH_PS_AREA_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "FLASH_PS_AREA_OFFSET not aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* (FLASH_PS_AREA_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */

/* TF-M storage must stay in flash bank 1: the OEMiROT secure watermark
 * covers the bank 1 Secure area, and TF-M marks the storage sectors Secure
 * at boot with the block-based registers.
 */
#if (FLASH_PS_AREA_OFFSET + FLASH_PS_AREA_SIZE) > (FLASH_B_SIZE)
#error "TF-M storage must be in flash bank 1"
#endif /* (FLASH_PS_AREA_OFFSET + FLASH_PS_AREA_SIZE) > FLASH_B_SIZE */

/* Secure image secondary slot */
#define FLASH_AREA_2_ID                 (FLASH_AREA_1_ID + 1)
#define FLASH_AREA_2_DEVICE_ID          (FLASH_AREA_1_DEVICE_ID)
#define FLASH_AREA_2_OFFSET             (0x200000)
/* Control Secure image secondary slot */
#if (FLASH_AREA_2_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "FLASH_AREA_2_OFFSET not aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* (FLASH_AREA_2_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */
#define FLASH_AREA_2_SIZE               (FLASH_S_PARTITION_SIZE)

/* Non-secure image secondary slot */
#define FLASH_AREA_3_ID                 (FLASH_AREA_2_ID + 1)
#define FLASH_AREA_3_DEVICE_ID          (FLASH_AREA_2_DEVICE_ID)
#define FLASH_AREA_3_OFFSET             (FLASH_AREA_2_OFFSET + FLASH_AREA_2_SIZE)
/* Control Non-secure image secondary slot */
#if (FLASH_AREA_3_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0
#error "FLASH_AREA_3_OFFSET not aligned on FLASH_AREA_IMAGE_SECTOR_SIZE"
#endif /* (FLASH_AREA_3_OFFSET % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0 */
#define FLASH_AREA_3_SIZE               (FLASH_NS_PARTITION_SIZE)

#define SECURE_IMAGE_OFFSET             (0x0)
#define SECURE_IMAGE_MAX_SIZE           FLASH_S_PARTITION_SIZE

#define NON_SECURE_IMAGE_OFFSET         (SECURE_IMAGE_OFFSET + SECURE_IMAGE_MAX_SIZE)
#define NON_SECURE_IMAGE_MAX_SIZE       FLASH_NS_PARTITION_SIZE

/* Flash device name used by the storage drivers
 * Name is defined in flash driver file: low_level_flash.c
 */
#define FLASH_DEV_NAME                  TFM_Driver_FLASH0
#define TFM_NV_COUNTERS_FLASH_DEV       TFM_Driver_FLASH0
#define TFM_HAL_FLASH_PROGRAM_UNIT      (0x10)

/* Internal Trusted Storage (ITS) Service definitions
 * Note: Further documentation of these definitions can be found in the
 * TF-M ITS Integration Guide.
 */
#define TFM_HAL_ITS_FLASH_DRIVER        TFM_Driver_FLASH0

/* In this target the CMSIS driver requires only the offset from the base
 * address instead of the full memory address.
 */
/* Base address of dedicated flash area for ITS */
#define TFM_HAL_ITS_FLASH_AREA_ADDR     FLASH_ITS_AREA_OFFSET
/* Size of dedicated flash area for ITS */
#define TFM_HAL_ITS_FLASH_AREA_SIZE     FLASH_ITS_AREA_SIZE
#define TFM_ITS_AREA_ADDR               FLASH_ITS_AREA_OFFSET
#define TFM_ITS_AREA_SIZE               FLASH_ITS_AREA_SIZE
#define ITS_RAM_FS_SIZE                 TFM_HAL_ITS_FLASH_AREA_SIZE
#define ITS_SECTOR_SIZE                 FLASH_AREA_IMAGE_SECTOR_SIZE
/* The sectors must be in consecutive memory location */
#define ITS_NBR_OF_SECTORS              (FLASH_ITS_AREA_SIZE / ITS_SECTOR_SIZE)
/* Number of physical erase sectors per logical FS block */
#define TFM_HAL_ITS_SECTORS_PER_BLOCK   (1)
/* Smallest flash programmable unit in bytes */
#define TFM_HAL_ITS_PROGRAM_UNIT        (0x10)

/* Protected Storage (PS) Service definitions
 * Note: Further documentation of these definitions can be found in the
 * TF-M PS Integration Guide.
 */
#define TFM_HAL_PS_FLASH_DRIVER         TFM_Driver_FLASH0

/* Base address of dedicated flash area for PS */
#define TFM_HAL_PS_FLASH_AREA_ADDR      FLASH_PS_AREA_OFFSET
/* Size of dedicated flash area for PS */
#define TFM_HAL_PS_FLASH_AREA_SIZE      FLASH_PS_AREA_SIZE
#define TFM_PS_AREA_ADDR                FLASH_PS_AREA_OFFSET
#define TFM_PS_AREA_SIZE                FLASH_PS_AREA_SIZE
#define PS_RAM_FS_SIZE                  TFM_HAL_PS_FLASH_AREA_SIZE
#define PS_SECTOR_SIZE                  FLASH_AREA_IMAGE_SECTOR_SIZE
/* The sectors must be in consecutive memory location */
#define PS_NBR_OF_SECTORS               (FLASH_PS_AREA_SIZE / PS_SECTOR_SIZE)
/* Number of physical erase sectors per logical FS block */
#define TFM_HAL_PS_SECTORS_PER_BLOCK    (1)
/* Smallest flash programmable unit in bytes */
#define TFM_HAL_PS_PROGRAM_UNIT         (0x10)

/* OTP / NV counter definitions */
#define TFM_OTP_NV_COUNTERS_AREA_SIZE   (FLASH_OTP_NV_COUNTERS_AREA_SIZE / 2)
#define TFM_OTP_NV_COUNTERS_AREA_ADDR   FLASH_OTP_NV_COUNTERS_AREA_OFFSET
#define TFM_OTP_NV_COUNTERS_SECTOR_SIZE FLASH_OTP_NV_COUNTERS_SECTOR_SIZE
#define TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR (TFM_OTP_NV_COUNTERS_AREA_ADDR + \
                                              TFM_OTP_NV_COUNTERS_AREA_SIZE)
/* NV Counters definitions */
#define TFM_NV_COUNTERS_AREA_ADDR       FLASH_NV_COUNTERS_AREA_OFFSET
#define TFM_NV_COUNTERS_AREA_SIZE       (0x20) /* 32 Bytes */
#define TFM_NV_COUNTERS_SECTOR_ADDR     FLASH_NV_COUNTERS_AREA_OFFSET
#define TFM_NV_COUNTERS_SECTOR_SIZE     FLASH_AREA_IMAGE_SECTOR_SIZE

/* OBK */
#define OBK_HDPL0_OFFSET                (0x00U)   /* First OBkey Hdpl 0 */
#define OBK_HDPL0_END                   (0xFFU)   /* Last OBKey Hdpl 0 */
#define OBK_HDPL1_OFFSET                (0x100U)  /* First OBkey Hdpl 1 */
#define OBK_HDPL1_END                   (0x8FFU)  /* Last OBKey Hdpl 1 */
#define OBK_HDPL2_OFFSET                (0x900U)  /* First OBkey Hdpl 2 */
#define OBK_HDPL2_END                   (0xBFFU)  /* Last OBKey Hdpl 2 */
#define OBK_HDPL3_OFFSET                (0xC00U)  /* First OBkey Hdpl 3 */
#define OBK_HDPL3_END                   (0x1FFFU) /* Last OBKey Hdpl 3 */

#endif /* __FLASH_LAYOUT_H__ */
