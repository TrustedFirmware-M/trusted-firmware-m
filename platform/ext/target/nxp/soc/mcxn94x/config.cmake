#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################## Dependencies ################################
set(TFM_PLATFORM_NXP_HAL_FILE_PATH         "LOCAL"      CACHE STRING     "Path to the NXP SDK hal")

############################# Platform ##########################################
set(CONFIG_TFM_USE_TRUSTZONE               ON           CACHE BOOL      "Use TrustZone")
set(TFM_MULTI_CORE_TOPOLOGY                OFF          CACHE BOOL      "Platform has multi core")

if(BL2)
############################ BL2 ########################################
set(BL2_S_IMAGE_START                  "0x10000"   CACHE STRING    "Base address of the secure image in configuration with BL2")
if(NXP_DEVICE IN_LIST NXP_SOC_FLASH_1MB_DEVICES)
set(BL2_NS_IMAGE_START                 "0x40000"   CACHE STRING    "Base address of the non secure image in configuration with BL2")
else()
set(BL2_NS_IMAGE_START                 "0x58000"   CACHE STRING    "Base address of the non secure image in configuration with BL2")
endif()
endif()

############################ Platform features ##########################################
set(MCUX_PSA_CRYPTO_DRIVER_ELS_PKC         OFF          CACHE BOOL      "Use psa-crypto-driver to use HW acceleration via driver wrappers")
set(USE_TFM_LPUART_FEATURE                 ON           CACHE BOOL      "LPUART enabled")
set(USE_ELS_PKC_HUK                        OFF          CACHE BOOL      "Use HUK via els_pkc")
set(USE_ELS_PKC_IAK                        OFF          CACHE BOOL      "Use IAK via els_pkc")
set(USE_HARDENED_PLATFORM_INIT             ON           CACHE BOOL      "Use hardening macros for MCXN94x platforms")

################################## LOG LEVEL #############################################################
set(TFM_SPM_LOG_LEVEL             LOG_LEVEL_INFO       CACHE STRING     "Set default SPM log level as INFO level" FORCE)
set(TFM_PARTITION_LOG_LEVEL       LOG_LEVEL_INFO       CACHE STRING     "Set default Secure Partition log level as INFO level" FORCE)
set(CONFIG_TFM_INCLUDE_STDLIBC          ON               CACHE BOOL      "Include standard C libraries and startup code")
