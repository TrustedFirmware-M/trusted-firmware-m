#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)

set(STM32H5F5J_DK_DIR ${CMAKE_CURRENT_LIST_DIR})
set(STM_COMMON_DIR ${STM32H5F5J_DK_DIR}/../common)

#def for stm32h5xx
include(${STM_COMMON_DIR}/stm32h5xx/CMakeLists.txt)

if(BL2)
    message(FATAL_ERROR "TF-M BL2 is not supported on this platform: use the direct boot (default) or STM32H5_OEMIROT_BOOT")
endif()

# The bank 1 secure watermark ends at the Secure image and TF-M storage
# follows the Non-Secure image (see flash_layout.h).
target_compile_definitions(tfm_spm PRIVATE STM32H5_SECURE_STORAGE_SECBB)

# ST OEMiROT boots TF-M and leaves MPU state that the common stm32h5xx
# target_cfg.c adapts to under this define. Without OEMiROT, TF-M is the
# first boot stage and its startup sets up tamper, RNG clock and HAL tick.
if(STM32H5_OEMIROT_BOOT)
    target_compile_definitions(tfm_spm PRIVATE STM32H5_OEMIROT_BOOT)
else()
    target_compile_definitions(tfm_s PRIVATE STM32H5_DIRECT_BOOT)
    target_compile_definitions(tfm_spm PRIVATE STM32H5_DIRECT_BOOT)
endif()

#========================= Platform defs ===============================#

# Specify the location of platform specific build dependencies.
target_sources(tfm_s
    PRIVATE
        ${STM_COMMON_DIR}/stm32h5xx/Device/Source/startup_stm32h5xx_s.c
)

if(NS)
    target_sources(platform_ns
        PRIVATE
            ${STM_COMMON_DIR}/stm32h5xx/Device/Source/startup_stm32h5xx_ns.c
    )
endif()

install(FILES
    ${STM32H5F5J_DK_DIR}/include/flash_layout.h
    ${STM32H5F5J_DK_DIR}/include/region_defs.h
    DESTINATION ${CMAKE_INSTALL_PREFIX}
)

#================ Scripts to program the direct boot flow ===============#
# With OEMiROT, images are signed and programmed with the STM32CubeH5
# OEMiROT provisioning scripts instead.
if(NOT STM32H5_OEMIROT_BOOT)
    set(IMAGE_MACROS_TO_PREPROCESS ${CMAKE_CURRENT_BINARY_DIR}/image_macros_to_preprocess.c)
    file(WRITE ${IMAGE_MACROS_TO_PREPROCESS}
        "#include \"flash_layout.h\"\n\n"
        "enum image_attributes {\n"
        "\tRE_IMAGE_FLASH_SECURE_LAST_OFFSET = (FLASH_AREA_1_OFFSET-0x1),\n"
        "\tRE_S_CODE_ADDRESS = (FLASH_BASE_ADDRESS+FLASH_AREA_0_OFFSET+OEMIROT_IMAGE_HEADER_SIZE),\n"
        "\tRE_NS_CODE_ADDRESS = (FLASH_NS_BASE_ADDRESS+FLASH_AREA_1_OFFSET+OEMIROT_IMAGE_HEADER_SIZE),\n"
        "};\n"
    )

    install(FILES
        ${IMAGE_MACROS_TO_PREPROCESS}
        DESTINATION ${CMAKE_INSTALL_PREFIX}
    )

    install(FILES
        ${STM32H5F5J_DK_DIR}/scripts/postbuild.sh
        ${STM32H5F5J_DK_DIR}/scripts/regression.sh
        ${STM32H5F5J_DK_DIR}/scripts/TFM_UPDATE.sh
        ${PREPROCESSOR_FILE}
        PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ
        DESTINATION ${CMAKE_INSTALL_PREFIX}
    )
endif()

################# Install platform files for NS build #################

# cpuarch.cmake is used to set things that related to the platform that are both
install(FILES       ${TARGET_PLATFORM_PATH}/cpuarch.cmake
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})

install(DIRECTORY   ${TARGET_PLATFORM_PATH}/ns/
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})

install(DIRECTORY   ${TARGET_PLATFORM_PATH}/include
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})

install(DIRECTORY   ${STM_COMMON_DIR}/hal/accelerator/
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/include
        FILES_MATCHING PATTERN "*.h")

install(DIRECTORY   ${PLATFORM_DIR}/ext/common
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/ext)

# Install test configs
install(DIRECTORY   ${TARGET_PLATFORM_PATH}/tests
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})
