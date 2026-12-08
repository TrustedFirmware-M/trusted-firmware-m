/**
  ******************************************************************************
  * @file    low_level_device.c
  * @author  MCD Application Team
  * @brief   This file contains device definition for low_level_device
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
#include "flash_layout.h"
#include "low_level_flash.h"


/* Partitions on SoC flash allowed to be written by TF-M */
static struct flash_range write_vect[] = {
#if FLASH_OTP_NV_COUNTERS_AREA_SIZE > 0
	{ FLASH_OTP_NV_COUNTERS_AREA_OFFSET, FLASH_OTP_NV_COUNTERS_AREA_OFFSET + FLASH_OTP_NV_COUNTERS_AREA_SIZE - 1 },
#endif
#if FLASH_AREA_SCRATCH_SIZE > 0
	{ FLASH_AREA_SCRATCH_OFFSET, FLASH_AREA_SCRATCH_OFFSET + FLASH_AREA_SCRATCH_SIZE - 1 },
#endif
#if FLASH_AREA_0_SIZE > 0
	{ FLASH_AREA_0_OFFSET, FLASH_AREA_0_OFFSET + FLASH_AREA_0_SIZE - 1 },
#endif
#if FLASH_AREA_1_SIZE > 0
	{ FLASH_AREA_1_OFFSET, FLASH_AREA_1_OFFSET + FLASH_AREA_1_SIZE - 1 },
#endif
#if FLASH_AREA_2_SIZE > 0
	{ FLASH_AREA_2_OFFSET, FLASH_AREA_2_OFFSET + FLASH_AREA_2_SIZE - 1 },
#endif
#if FLASH_AREA_3_SIZE > 0
	{ FLASH_AREA_3_OFFSET, FLASH_AREA_3_OFFSET + FLASH_AREA_3_SIZE - 1 },
#endif
	{ TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR, TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR + TFM_OTP_NV_COUNTERS_AREA_SIZE - 1 },
};

/* Partitions on SoC flash allowed to be erased by TF-M */
static struct flash_range erase_vect[] = {
#if FLASH_OTP_NV_COUNTERS_AREA_SIZE > 0
	{ FLASH_OTP_NV_COUNTERS_AREA_OFFSET, FLASH_OTP_NV_COUNTERS_AREA_OFFSET + FLASH_OTP_NV_COUNTERS_AREA_SIZE - 1 },
#endif
#if FLASH_AREA_SCRATCH_SIZE > 0
	{ FLASH_AREA_SCRATCH_OFFSET, FLASH_AREA_SCRATCH_OFFSET + FLASH_AREA_SCRATCH_SIZE - 1 },
#endif
#if FLASH_AREA_0_SIZE > 0
	{ FLASH_AREA_0_OFFSET, FLASH_AREA_0_OFFSET + FLASH_AREA_0_SIZE - 1 },
#endif
#if FLASH_AREA_1_SIZE > 0
	{ FLASH_AREA_1_OFFSET, FLASH_AREA_1_OFFSET + FLASH_AREA_1_SIZE - 1 },
#endif
#if FLASH_AREA_2_SIZE > 0
	{ FLASH_AREA_2_OFFSET, FLASH_AREA_2_OFFSET + FLASH_AREA_2_SIZE - 1 },
#endif
#if FLASH_AREA_3_SIZE > 0
	{ FLASH_AREA_3_OFFSET, FLASH_AREA_3_OFFSET + FLASH_AREA_3_SIZE - 1 },
#endif
	{ TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR, TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR + TFM_OTP_NV_COUNTERS_AREA_SIZE - 1 },
};

/* Partitions on SoC flash mapped to secure address range */
static struct flash_range secure_vect[] = {
#if FLASH_OTP_NV_COUNTERS_AREA_SIZE > 0
	{ FLASH_OTP_NV_COUNTERS_AREA_OFFSET, FLASH_OTP_NV_COUNTERS_AREA_OFFSET + FLASH_OTP_NV_COUNTERS_AREA_SIZE - 1 },
#endif
#if FLASH_AREA_SCRATCH_SIZE > 0
	{ FLASH_AREA_SCRATCH_OFFSET, FLASH_AREA_SCRATCH_OFFSET + FLASH_AREA_SCRATCH_SIZE - 1 },
#endif
#if FLASH_AREA_0_SIZE > 0
	{ FLASH_AREA_0_OFFSET, FLASH_AREA_0_OFFSET + FLASH_AREA_0_SIZE - 1 },
#endif
	{ TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR, TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR + TFM_OTP_NV_COUNTERS_AREA_SIZE - 1 },
};

struct low_level_device FLASH0_DEV = {
	.erase = { .nb = sizeof(erase_vect) / sizeof(struct flash_range), .range = erase_vect },
	.write = { .nb = sizeof(write_vect) / sizeof(struct flash_range), .range = write_vect },
	.secure = { .nb = sizeof(secure_vect) / sizeof(struct flash_range), .range = secure_vect },
	.read_error = 1
};