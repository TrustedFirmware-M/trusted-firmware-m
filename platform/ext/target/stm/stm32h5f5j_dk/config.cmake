#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################## BL2 #################################################
# TF-M BL2 is not supported. TF-M boots directly from SECBOOTADD, or from ST's
# OEMiROT (STM32CubeH5), which then owns image authentication, installation
# and rollback.
set(BL2                                  OFF         CACHE BOOL      "TF-M BL2 is not supported on this platform")
set(STM32H5_OEMIROT_BOOT                 OFF         CACHE BOOL      "TF-M is booted by ST OEMiROT instead of directly from SECBOOTADD")
################################## Dependencies ########################################
set(TFM_PARTITION_PLATFORM               ON          CACHE BOOL      "Enable platform partition")
set(TFM_PARTITION_CRYPTO                 ON          CACHE BOOL      "Enable Crypto partition")
set(TFM_PARTITION_INTERNAL_TRUSTED_STORAGE ON        CACHE BOOL      "Enable Internal Trusted Storage partition")
set(TFM_PARTITION_PROTECTED_STORAGE      ON          CACHE BOOL      "Enable Protected Storage partition")
if(TEST_PSA_API STREQUAL "INITIAL_ATTESTATION")
    # The PSA Initial Attestation test suite requires the partition
    set(TFM_PARTITION_INITIAL_ATTESTATION    ON          CACHE BOOL      "Enable Initial Attestation partition")
else()
    set(TFM_PARTITION_INITIAL_ATTESTATION    OFF         CACHE BOOL      "Disable Initial Attestation partition")
endif()
set(TFM_PARTITION_FIRMWARE_UPDATE        OFF         CACHE BOOL      "OEMiROT owns firmware update")
set(CRYPTO_HW_ACCELERATOR                ON          CACHE BOOL      "Enable the STM crypto hardware accelerator")
set(TF_PSA_CRYPTO_BUILD_TYPE             minsizerel  CACHE STRING    "Build type of TF-PSA-Crypto library")
set(CONFIG_TFM_USE_TRUSTZONE             ON          CACHE BOOL      "Use TrustZone")
################################## LOG LEVEL ###########################################
set(TFM_SPM_LOG_LEVEL                    LOG_LEVEL_INFO       CACHE STRING "Set default SPM log level as INFO level")
set(TFM_PARTITION_LOG_LEVEL              LOG_LEVEL_INFO       CACHE STRING "Set default Secure Partition log level as INFO level")
################################## Platform-specific configurations ####################################
