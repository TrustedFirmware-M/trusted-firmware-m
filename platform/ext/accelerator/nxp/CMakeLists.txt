#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT DEFINED PLATFORM_DIR)
    set(PLATFORM_DIR ../../.. CACHE PATH "Path to platform dir")
endif()

################################ BL2 ###########################################
if (BL2)
    # The NXP HW crypto drivers do not implement the PSA unified driver API
    # yet, which BL2 (MCUboot) requires. Keep BL2 on the software crypto
    # implementation by providing an empty accelerator config.
    target_compile_definitions(bl2_crypto_config
        INTERFACE
            TF_PSA_CRYPTO_ACCELERATOR_CONFIG_FILE="${CMAKE_CURRENT_SOURCE_DIR}/bl2_disabled_crypto_accelerator_config.h"
    )
endif()

# Platform specific HW accelerator configuration
include(${PLATFORM_DIR}/ext/target/${TFM_PLATFORM}/accelerator/CMakeLists.txt)

############################ Crypto Service ####################################
if (TFM_PARTITION_CRYPTO)
    target_link_libraries(crypto_service_tfpsacrypto
        PUBLIC
            crypto_service_crypto_hw
    )

    target_compile_definitions(crypto_service_tfpsacrypto
        PUBLIC
            CRYPTO_HW_ACCELERATOR
            $<$<BOOL:${CONFIG_PSA_CRYPTO_DRIVER_SGI_PKC}>:PSA_CRYPTO_DRIVER_SGI>
            $<$<BOOL:${CONFIG_PSA_CRYPTO_DRIVER_SGI_PKC}>:PSA_CRYPTO_DRIVER_PKC>
            $<$<BOOL:${CONFIG_MCUX_PSA_CRYPTO_DRIVER_ELS_PKC}>:PSA_CRYPTO_DRIVER_ELS_PKC>
    )

    target_compile_options(crypto_service_tfpsacrypto
        PRIVATE
            $<$<C_COMPILER_ID:GNU>:-Wno-unused-parameter>
    )

    # crypto_service_builtin needs the same driver defines as
    # crypto_service_tfpsacrypto, so that the size of the PSA operation
    # structures (for example psa_hash_operation_t) matches in both.
    target_compile_definitions(crypto_service_builtin
        PUBLIC
            $<$<BOOL:${CONFIG_PSA_CRYPTO_DRIVER_SGI_PKC}>:PSA_CRYPTO_DRIVER_SGI>
            $<$<BOOL:${CONFIG_PSA_CRYPTO_DRIVER_SGI_PKC}>:PSA_CRYPTO_DRIVER_PKC>
            $<$<BOOL:${CONFIG_MCUX_PSA_CRYPTO_DRIVER_ELS_PKC}>:PSA_CRYPTO_DRIVER_ELS_PKC>
    )
endif()
