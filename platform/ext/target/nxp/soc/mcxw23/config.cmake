#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################## Dependencies ################################
set(TFM_PLATFORM_NXP_HAL_FILE_PATH  "LOCAL"        CACHE STRING "Path to the NXP SDK hal")

############################# Platform ##########################################
set(CONFIG_TFM_USE_TRUSTZONE        ON             CACHE BOOL   "Use TrustZone")
set(TFM_MULTI_CORE_TOPOLOGY         OFF            CACHE BOOL   "Platform has multi core")

if(BL2)
############################# BL2 ########################################
set(BL2_S_IMAGE_START               "0x10000"      CACHE STRING "Base address of the secure image in configuration with BL2")
set(BL2_NS_IMAGE_START              "0x40000"      CACHE STRING "Base address of the non secure image in configuration with BL2")
set(MCUBOOT_ALIGN_VAL               16             CACHE STRING "Align option for MCUboot and imgtool, flash program unit is 16 bytes")
endif()

############################ Platform features ##########################################
set(PSA_CRYPTO_DRIVER_CASPER        OFF            CACHE BOOL   "Use HW accel via casper")
set(PSA_CRYPTO_DRIVER_HASHCRYPT     OFF            CACHE BOOL   "Use HW accel via hashcrypt")
set(USE_HARDENED_PLATFORM_INIT      ON             CACHE BOOL   "Use hardening macros for MCXW23 platforms")
set(PLATFORM_USE_TFM_FAULT_HANDLERS ON             CACHE BOOL   "Platform fault handlers are disabled and tfm ones are used")

################################## LOG LEVEL #############################################################
set(TFM_SPM_LOG_LEVEL               LOG_LEVEL_INFO CACHE STRING "Set default SPM log level as INFO level" FORCE)
set(TFM_PARTITION_LOG_LEVEL         LOG_LEVEL_INFO CACHE STRING "Set default Secure Partition log level as INFO level" FORCE)
set(CONFIG_TFM_INCLUDE_STDLIBC      ON             CACHE BOOL   "Include standard C libraries and startup code")
