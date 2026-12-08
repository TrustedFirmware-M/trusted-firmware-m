#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright (c) 2026 STMicroelectronics. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)
set(CMAKE_CURRENT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})

# Note CMAKE_CURRENT_SOURCE_DIR is /trusted-firmware-m/platform/ext/target/stm/common/stm32u3xx the directory where is located this CMakeLists.txt file

if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> CMAKELISTS.TXT Start of STM32U3xx")
message(STATUS "########################>>> CMAKE_CURRENT_LIST_DIR = ${CMAKE_CURRENT_LIST_DIR}")
message(STATUS "########################>>> CMAKE_CURRENT_SOURCE_DIR = ${CMAKE_CURRENT_SOURCE_DIR}")
endif()

#========================= Platform region defs ===============================#

target_include_directories(platform_region_defs
    INTERFACE
        partition
        include
        ${CMAKE_CURRENT_SOURCE_DIR}/boards
)

target_compile_definitions(platform_region_defs
    INTERFACE
        $<$<BOOL:${TFM_OTP_DEFAULT_PROVIONNING}>:TFM_OTP_DEFAULT_PROVIONNING>
        $<$<BOOL:${DEFAULT_SHARED_DATA}>:DEFAULT_SHARED_DATA>
        $<$<OR:$<BOOL:${TEST_NS}>,$<BOOL:${TEST_S}>>:FLASH_LAYOUT_FOR_TEST>
        STM32_FLASH_LAYOUT_BEGIN_OFFSET=${STM32_FLASH_LAYOUT_BEGIN_OFFSET}
)

if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> STM32U3xx : Platform region defs")
message(STATUS "########################>>> TFM_OTP_DEFAULT_PROVIONNING = ${TFM_OTP_DEFAULT_PROVIONNING}")
message(STATUS "########################>>> DEFAULT_SHARED_DATA = ${DEFAULT_SHARED_DATA}")
message(STATUS "########################>>> TEST_NS = ${TEST_NS}")
message(STATUS "########################>>> TEST_S = ${TEST_S}")
message(STATUS "########################>>> STM32_FLASH_LAYOUT_BEGIN_OFFSET = ${STM32_FLASH_LAYOUT_BEGIN_OFFSET}")
endif()

#========================= Platform common defs ===============================#
target_add_scatter_file(tfm_s
    $<$<C_COMPILER_ID:ARMClang>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/armclang/tfm_common_s.sct>
    $<$<C_COMPILER_ID:GNU>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/gcc/tfm_common_s.ld>
    $<$<C_COMPILER_ID:IAR>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/iar/tfm_common_s.icf>
)

# Note STM_COMMON_DIR is /trusted-firmware-m/platform/ext/target/stm/common
if(BL2 STREQUAL "ON")
    target_add_scatter_file(bl2
        $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32u3xx/template/gcc/bl2.ld>
        $<$<C_COMPILER_ID:ARMClang>:${STM_COMMON_DIR}/stm32u3xx/template/armclang/bl2.sct>
        $<$<C_COMPILER_ID:IAR>:${STM_COMMON_DIR}/stm32u3xx/template/iar/bl2.icf>
    )
endif()

if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> STM32U3xx : Platform common defs")
message(STATUS "########################>>> STM_COMMON_DIR = ${STM_COMMON_DIR}")
endif()


#========================= Platform Secure ====================================#

# Note CMAKE_SOURCE_DIR is /trusted-firmware-m/
# Note MBEDCRYPTO_PATH is empty

target_include_directories(platform_s
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${STM_COMMON_DIR}/hal/Native_Driver
        ${STM_COMMON_DIR}/hal/CMSIS_Driver
        ${CMAKE_CURRENT_SOURCE_DIR}/Device/Include
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Inc
        ${CMAKE_CURRENT_SOURCE_DIR}/secure
        ${MBEDCRYPTO_PATH}/library
        ${CMAKE_SOURCE_DIR}/include
)

target_compile_definitions(platform_s
    PUBLIC
        $<$<BOOL:${TFM_OTP_DEFAULT_PROVIONNING}>:TFM_OTP_DEFAULT_PROVIONNING>
        $<$<BOOL:${DEFAULT_SHARED_DATA}>:DEFAULT_SHARED_DATA>
        STM32_FLASH_LAYOUT_BEGIN_OFFSET=${STM32_FLASH_LAYOUT_BEGIN_OFFSET}
)

target_sources(platform_s
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/secure/system_stm32u3xx.c
        ${STM_COMMON_DIR}/hal/Native_Driver/mpu_armv8m_drv.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal.c
        ${CMAKE_CURRENT_SOURCE_DIR}/secure/low_level_device.c
        ${STM_COMMON_DIR}/hal/CMSIS_Driver/low_level_flash.c
        ${STM_COMMON_DIR}/hal/CMSIS_Driver/low_level_com.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_flash.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_flash_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_dma.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_dma_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_pwr.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_pwr_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_gpio.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_uart.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_uart_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rcc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rcc_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_gtzc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_cortex.c
        $<$<BOOL:${TFM_PARTITION_PLATFORM}>:${CMAKE_CURRENT_SOURCE_DIR}/secure/tfm_platform_system.c>
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rng.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rng_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rtc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_icache.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rtc_ex.c
        $<$<STREQUAL:"${TFM_FIH_PROFILE}","HIGH">:${PLATFORM_DIR}/ext/common/template/tfm_fih_platform.c>
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_hash.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_pka.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_cryp.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_cryp_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_i2c.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_i2c_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_icache.c
        ${STM_COMMON_DIR}/hal/Native_Driver/low_level_rng.c
)

target_compile_options(platform_s
    PUBLIC
        ${COMPILER_CMSE_FLAG}
)

# GNU ld and IAR does not deal well with strong functions in static libraries
# overriding weak functions in object files. For this reason, files with strong
# functions are linked as an object file. This issue does not affect armclang,
# but the fix is compatible.
target_sources(tfm_s
    PRIVATE
        ${STM_COMMON_DIR}/hal/Native_Driver/tick.c
)


if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> STM32U3xx : Platform Secure")
message(STATUS "########################>>> MBEDCRYPTO_PATH = ${MBEDCRYPTO_PATH}")
message(STATUS "########################>>> CMAKE_SOURCE_DIR = ${CMAKE_SOURCE_DIR}")
message(STATUS "########################>>> TFM_PARTITION_PLATFORM = ${TFM_PARTITION_PLATFORM}")
message(STATUS "########################>>> STM_COMMON_DIR = ${STM_COMMON_DIR}")
message(STATUS "########################>>> PLATFORM_DIR = ${PLATFORM_DIR}")
endif()


#========================= Platform Non-Secure ================================#

# Install linker scripts
install(FILES
    ${STM_COMMON_DIR}/hal/template/iar/appli_ns.icf
    ${STM_COMMON_DIR}/hal/template/gcc/appli_ns.ld
    ${STM_COMMON_DIR}/hal/template/armclang/appli_ns.sct
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/linker_scripts
)

install(DIRECTORY
    ${CMAKE_CURRENT_SOURCE_DIR}/Device/Include
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/Device
)

install(FILES
    ${PLATFORM_DIR}/ext/common/test_interrupt.h
    ${PLATFORM_DIR}/include/tfm_plat_defs.h
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/include
)

install(DIRECTORY
    ${CMAKE_CURRENT_SOURCE_DIR}/hal/Inc
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/hal
)

install(FILES
    ${STM_COMMON_DIR}/hal/CMSIS_Driver/low_level_com.c
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/CMSIS_Driver
)
install(FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/system_stm32u3xx.c
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/Device/Source/
)

install(FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/boards/cmsis.h
    ${CMAKE_CURRENT_SOURCE_DIR}/boards/target_cfg.h
    ${CMAKE_CURRENT_SOURCE_DIR}/boards/tfm_peripherals_def.h
    $<$<BOOL:${FLOW_CONTROL}>:${CMAKE_CURRENT_SOURCE_DIR}/boards/target_flowcontrol.h>
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/include
)

install(FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_dma.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_dma_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_pwr.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_pwr_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rcc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_gpio.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_uart.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_uart_ex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_cortex.c
        ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rcc_ex.c
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/hal/Src
)


if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> STM32U3xx : Platform Non-Secure")
message(STATUS "########################>>> INSTALL_PLATFORM_NS_DIR = ${INSTALL_PLATFORM_NS_DIR}")
endif()

#========================= Platform BL2 =======================================#

if(BL2 STREQUAL "ON")
    target_include_directories(platform_bl2
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${STM_COMMON_DIR}/hal/Native_Driver
            ${STM_COMMON_DIR}/hal/CMSIS_Driver
            ${CMAKE_CURRENT_SOURCE_DIR}/Device/Include
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Inc
            ${MCUBOOT_PATH}/boot/bootutil/include
			${MCUBOOT_PATH}/boot/bootutil/src
            $<TARGET_PROPERTY:bl2,BINARY_DIR>/ext/mcuboot
            ${CMAKE_SOURCE_DIR}/bl2/ext/mcuboot/include
            ${CMAKE_CURRENT_SOURCE_DIR}/bl2
            ${CMAKE_SOURCE_DIR}/interface/include
    )

    target_sources(platform_bl2
        PRIVATE
			${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/system_stm32u3xx.c
            ${CMAKE_CURRENT_SOURCE_DIR}/bl2/boot_hal_bl2.c
            ${STM_COMMON_DIR}/hal/Native_Driver/mpu_armv8m_drv.c
            ${CMAKE_CURRENT_SOURCE_DIR}/bl2/low_level_security.c
            ${CMAKE_CURRENT_SOURCE_DIR}/bl2/low_level_device.c
            ${STM_COMMON_DIR}/hal/CMSIS_Driver/low_level_flash.c
            ${STM_COMMON_DIR}/hal/CMSIS_Driver/low_level_com.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_flash.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_flash_ex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_pwr_ex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_dma.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_dma_ex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_pwr.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rcc.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rcc_ex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_cortex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_gpio.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_uart.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_uart_ex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_gtzc.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_hash.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_pka.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_cryp.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_cryp_ex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rng.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rng_ex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rtc.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_rtc_ex.c
            ${CMAKE_CURRENT_SOURCE_DIR}/hal/Src/stm32u3xx_hal_icache.c
            ${STM_COMMON_DIR}/hal/Native_Driver/low_level_rng.c
    )

    # Add sources TF-PSA-Crypto for BL2
    target_sources(bl2
        PRIVATE
            ${TF_PSA_CRYPTO_PATH}/utilities/constant_time.c
            ${TF_PSA_CRYPTO_PATH}/drivers/builtin/src/cipher.c
            ${TF_PSA_CRYPTO_PATH}/drivers/builtin/src/cipher_wrap.c
            ${TF_PSA_CRYPTO_PATH}/drivers/builtin/src/psa_crypto_cipher.c
    )

    target_include_directories(bl2
        PRIVATE
            ${TF_PSA_CRYPTO_PATH}/utilities
            ${TF_PSA_CRYPTO_PATH}/drivers/builtin/include
    )

    # for BL2 Crypto: provide mbedtls_psa_external_get_random()
    target_sources(bl2_crypto
        PRIVATE
            ${STM_COMMON_DIR}/hal/accelerator/rng.c
    )

    target_compile_options(platform_bl2
        PUBLIC
            ${COMPILER_CMSE_FLAG}
    )

    # GNU ld and IAR does not deal well with strong functions in static libraries
    # overriding weak functions in object files. For this reason, files with strong
    # functions are linked as an object file. This issue does not affect armclang,
    # but the fix is compatible.
    target_sources(bl2
        PRIVATE
            ${STM_COMMON_DIR}/hal/Native_Driver/tick.c
            ${CMAKE_CURRENT_SOURCE_DIR}/bl2/stm32u3xx_hal_msp.c
    )

endif()

if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> STM32U3xx : Platform BL2")
message(STATUS "########################>>> MCUBOOT_PATH = ${MCUBOOT_PATH}")
message(STATUS "########################>>> CMAKE_SOURCE_DIR = ${CMAKE_SOURCE_DIR}")
message(STATUS "########################>>> STM_COMMON_DIR = ${STM_COMMON_DIR}")
message(STATUS "########################>>> TF_PSA_CRYPTO_PATH = ${TF_PSA_CRYPTO_PATH}")
message(STATUS "########################>>> COMPILER_CMSE_FLAG = ${COMPILER_CMSE_FLAG}")
endif()

#========================= tfm_spm ============================================#

target_sources(tfm_spm
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/secure/target_cfg.c
        ${CMAKE_CURRENT_SOURCE_DIR}/secure/tfm_hal_isolation.c
        ${CMAKE_CURRENT_SOURCE_DIR}/secure/tfm_hal_platform.c
)
install(FILES
        ${STM_COMMON_DIR}/scripts/stm_tool.py
        ${STM_COMMON_DIR}/scripts/bin2hex.py
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../../../../bl2/ext/mcuboot/scripts/macro_parser.py
        DESTINATION ${CMAKE_INSTALL_PREFIX}/scripts )

if (${CMAKE_C_COMPILER_ID} STREQUAL GNU)
    set(PREPROCESSOR_FILE ${STM_COMMON_DIR}/scripts/gcc/preprocess.sh)
elseif (${CMAKE_C_COMPILER_ID} STREQUAL ARMClang)
    set(PREPROCESSOR_FILE ${STM_COMMON_DIR}/scripts/armclang/preprocess.sh)
else()
    set(PREPROCESSOR_FILE ${STM_COMMON_DIR}/scripts/iar/preprocess.sh)
endif()

if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> STM32U3xx : tfm_spm")
message(STATUS "########################>>> CMAKE_CURRENT_SOURCE_DIR = ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "########################>>> STM_COMMON_DIR = ${STM_COMMON_DIR}")
message(STATUS "########################>>> CMAKE_INSTALL_PREFIX = ${CMAKE_INSTALL_PREFIX}")
message(STATUS "########################>>> CMAKE_C_COMPILER_ID = ${CMAKE_C_COMPILER_ID}")
endif()

#================script to program the binary generated=============================""

if(BL2 STREQUAL "ON")
install(FILES ${STM_COMMON_DIR}/stm32u3xx/scripts/regression.sh
         ${PREPROCESSOR_FILE}
         ${STM_COMMON_DIR}/stm32u3xx/scripts/TFM_UPDATE.sh
         ${STM_COMMON_DIR}/scripts/TFM_BIN2HEX.sh
         ${STM_COMMON_DIR}/stm32u3xx/scripts/postbuild.sh
         PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ
         DESTINATION ${CMAKE_INSTALL_PREFIX} )
else()
install(FILES ${STM_COMMON_DIR}/stm32u3xx/scripts_wo_bl2/regression.sh
         ${PREPROCESSOR_FILE}
         ${STM_COMMON_DIR}/stm32u3xx/scripts_wo_bl2/TFM_UPDATE.sh
         ${STM_COMMON_DIR}/stm32u3xx/scripts_wo_bl2/postbuild.sh
         PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ
         DESTINATION ${CMAKE_INSTALL_PREFIX} )
endif()

install(FILES       ${CMAKE_CURRENT_LIST_DIR}/Device/Source/startup_stm32u3xx_ns.c
					${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/system_stm32u3xx.c
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/Device/Source)

install(DIRECTORY   ${CMAKE_CURRENT_LIST_DIR}/hal/Inc
                    ${CMAKE_CURRENT_LIST_DIR}/hal/Src
                    ${STM_COMMON_DIR}/hal/CMSIS_Driver
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/hal)

install(DIRECTORY   ${CMAKE_CURRENT_LIST_DIR}/Device/Include
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/Device)

install(DIRECTORY   ${CMAKE_CURRENT_LIST_DIR}/boards
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})


if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> STM32U3xx : script to program the binary generated")
message(STATUS "########################>>> PREPROCESSOR_FILE = ${PREPROCESSOR_FILE}")
message(STATUS "########################>>> STM_COMMON_DIR = ${STM_COMMON_DIR}")
message(STATUS "########################>>> CMAKE_INSTALL_PREFIX = ${CMAKE_INSTALL_PREFIX}")
message(STATUS "########################>>> CMAKE_CURRENT_LIST_DIR = ${CMAKE_CURRENT_LIST_DIR}")
message(STATUS "########################>>> CMAKE_CURRENT_LIST_DIR = ${CMAKE_CURRENT_LIST_DIR}")
message(STATUS "########################>>> INSTALL_PLATFORM_NS_DIR = ${INSTALL_PLATFORM_NS_DIR}")
endif()

if(BL2 STREQUAL "ON")

set(FLAGS_FOR_BL2_PREPROCESSING
    "#define BL2\n"
	)
  
set(CONTENT_FOR_BL2_PREPROCESSING
    "#define STM32_FLASH_LAYOUT_BEGIN_OFFSET (${STM32_FLASH_LAYOUT_BEGIN_OFFSET})\n\n"
    "#include \"flash_layout.h\"\n\n"
    "enum bl2_image_attributes {\n"
    "\tRE_IMAGE_FLASH_ADDRESS_SECURE = (FLASH_BASE_ADDRESS+FLASH_AREA_0_OFFSET),\n"
    "\tRE_IMAGE_FLASH_ADDRESS_NON_SECURE = (FLASH_BASE_ADDRESS+FLASH_AREA_1_OFFSET),\n"
    "\tRE_BL2_BIN_ADDRESS = (FLASH_BASE_ADDRESS+FLASH_AREA_BL2_BIN_OFFSET),\n"
    "#if defined(FLASH_BL2_NVCNT_AREA_OFFSET)\n"
    "\tRE_BL2_NVMCNT_ADDRESS = (FLASH_BASE_ADDRESS+FLASH_BL2_NVCNT_AREA_OFFSET),\n"
    "#else\n"
    "\tRE_BL2_NVMCNT_ADDRESS = 0x0,\n"
    "#endif\n"
    "#if defined(FLASH_AREA_OTP_OFFSET)\n"
    "\tRE_BL2_PROVISION_ADDRESS = (FLASH_BASE_ADDRESS+FLASH_AREA_OTP_OFFSET),\n"
    "#else\n"
    "\tRE_BL2_PROVISION_ADDRESS = 0x0,\n"
    "#endif\n"
    "\tRE_BL2_BOOT_ADDRESS = (FLASH_BASE_ADDRESS+FLASH_AREA_BL2_OFFSET),\n"
    "\tRE_BL2_WRP_START = (FLASH_AREA_BL2_OFFSET),\n"
    "\tRE_BL2_WRP_END = (FLASH_BL2_HDP_END),\n"
    "\tRE_BL2_HDP_END = (FLASH_BL2_HDP_END),\n"
    "\tRE_IMAGE_FLASH_SECURE_UPDATE = (FLASH_BASE_ADDRESS+FLASH_AREA_2_OFFSET),\n"
    "\tRE_IMAGE_FLASH_NON_SECURE_UPDATE = (FLASH_BASE_ADDRESS+FLASH_AREA_3_OFFSET),\n"
    "\tRE_IMAGE_FLASH_UNUSED = (FLASH_BASE_ADDRESS+FLASH_AREA_3_OFFSET+FLASH_AREA_3_SIZE),\n"
    "\tRE_IMAGE_FLASH_SCRATCH = (FLASH_BASE_ADDRESS+FLASH_AREA_SCRATCH_OFFSET),\n"
    "#if defined(FLASH_OTP_NV_COUNTERS_AREA_OFFSET)\n"
    "\tRE_IMAGE_FLASH_NV_COUNTERS = (FLASH_BASE_ADDRESS+FLASH_OTP_NV_COUNTERS_AREA_OFFSET),\n"
    "#else\n"
    "\tRE_IMAGE_FLASH_NV_COUNTERS = (FLASH_BASE_ADDRESS+FLASH_NV_COUNTERS_AREA_OFFSET),\n"
    "#endif\n"
    "\tRE_IMAGE_FLASH_NV_PS = (FLASH_BASE_ADDRESS+FLASH_PS_AREA_OFFSET),\n"
    "\tRE_IMAGE_FLASH_NV_ITS = (FLASH_BASE_ADDRESS+FLASH_ITS_AREA_OFFSET),\n"
	"\tRE_IMAGE_FLASH_SECURE_LAST_OFFSET = (FLASH_AREA_1_OFFSET-0x1),\n"
)
if(MCUBOOT_ENC_IMAGES)
    set(CONTENT_ENCRYPTED
    "\tRE_IMAGE_ENCRYPTED = 0x01\n}\;"
    )
else()
    set(CONTENT_ENCRYPTED
    "\tRE_IMAGE_ENCRYPTED = 0x0\n}\;"
    )
endif()
string(CONCAT BL2_PREPROCESSING ${FLAGS_FOR_BL2_PREPROCESSING}
       ${CONTENT_FOR_BL2_PREPROCESSING}
       ${CONTENT_ENCRYPTED})
	   
else()	#if (BL2 STREQUAL "ON")	

set(FLAGS_FOR_PREPROCESSING
    "#define NOT_USED\n"
    )
		 
set(CONTENT_FOR_PREPROCESSING
    "#define STM32_FLASH_LAYOUT_BEGIN_OFFSET (${STM32_FLASH_LAYOUT_BEGIN_OFFSET})\n\n"
    "#include \"flash_layout.h\"\n\n"
    "enum image_attributes {\n"
    "\tRE_IMAGE_FLASH_ADDRESS_SECURE = (FLASH_BASE_ADDRESS+FLASH_AREA_0_OFFSET),\n"
    "\tRE_IMAGE_FLASH_ADDRESS_NON_SECURE = (FLASH_BASE_ADDRESS+FLASH_AREA_1_OFFSET),\n"
    "\tRE_IMAGE_FLASH_SECURE_UPDATE = (FLASH_BASE_ADDRESS+FLASH_AREA_2_OFFSET),\n"
    "\tRE_IMAGE_FLASH_NON_SECURE_UPDATE = (FLASH_BASE_ADDRESS+FLASH_AREA_3_OFFSET),\n"
    "#if defined(FLASH_AREA_OTP_OFFSET)\n"
    "\tRE_BL2_PROVISION_ADDRESS = (FLASH_BASE_ADDRESS+FLASH_AREA_OTP_OFFSET),\n"
    "#else\n"
    "\tRE_BL2_PROVISION_ADDRESS = 0x0,\n"
    "#endif\n"
    "\tRE_BOOT_ADDRESS = (FLASH_BASE_ADDRESS+FLASH_AREA_0_OFFSET+BL2_HEADER_SIZE),\n"
    "\tRE_IMAGE_FLASH_NV_COUNTERS = (FLASH_BASE_ADDRESS+FLASH_OTP_NV_COUNTERS_AREA_OFFSET),\n"
    "\tRE_IMAGE_FLASH_NV_PS = (FLASH_BASE_ADDRESS+FLASH_PS_AREA_OFFSET),\n"
    "\tRE_IMAGE_FLASH_NV_ITS = (FLASH_BASE_ADDRESS+FLASH_ITS_AREA_OFFSET),\n"
    "\tRE_IMAGE_FLASH_SECURE_LAST_OFFSET = (FLASH_AREA_1_OFFSET-0x1),\n"
    "}\;"
)

string(CONCAT BL2_PREPROCESSING ${FLAGS_FOR_PREPROCESSING}
       ${CONTENT_FOR_PREPROCESSING}
       )

   
endif()

if(CMAKE_TXT_DEBUG)
message(STATUS "########################>>> CMAKELISTS.TXT End of STM32U3xx")
endif()



