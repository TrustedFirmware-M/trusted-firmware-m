#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright (c) 2026 STMicroelectronics. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)

if(POLICY CMP0115)
    cmake_policy(SET CMP0115 OLD)
endif()


if(CMAKE_TXT_DEBUG)
message(STATUS "#################>>> CMAKELISTS.TXT Start of nucleo_u3c5zi_q")
endif()


set(NUCLEO-U3C5ZI-Q_DIR ${CMAKE_CURRENT_LIST_DIR})
set(STM_COMMON_DIR ${NUCLEO-U3C5ZI-Q_DIR}/../common)

if(CMAKE_TXT_DEBUG)
message(STATUS "#################>>> nucleo_u3c5zi_q before include of stm32u3xx/CMakeLists.txt")
message(STATUS "#################>>> NUCLEO-U3C5ZI-Q_DIR = ${NUCLEO-U3C5ZI-Q_DIR}")
message(STATUS "#################>>> STM_COMMON_DIR = ${STM_COMMON_DIR}")
endif()

#def for stm32u3xx
include(${STM_COMMON_DIR}/stm32u3xx/CMakeLists.txt)

if(CMAKE_TXT_DEBUG)
message(STATUS "#################>>> nucleo_u3c5zi_q after include of stm32u3xx/CMakeLists.txt")
endif()

#========================= Platform defs ===============================#

# Specify the location of platform specific build dependencies.
target_sources(tfm_s
    PRIVATE
        ${STM_COMMON_DIR}/stm32u3xx/Device/Source/startup_stm32u3xx_s.c
)

target_sources(platform_s
    PRIVATE
        ${STM_COMMON_DIR}/hal/provision/otp_provision.c
)

# RGA BEGIN : as NS_TARGET_NAME seems to be empty to be removed
#if(NS)
#target_sources(${NS_TARGET_NAME}
#        PRIVATE
#            ${STM_COMMON_DIR}/stm32u3xx/Device/Source/startup_stm32u3xx_ns.c
#    )
#endif()
# RGA END : as NS_TARGET_NAME seems to be empty to be removed

if(BL2)
    target_sources(bl2
        PRIVATE
            ${STM_COMMON_DIR}/stm32u3xx/Device/Source/startup_stm32u3xx_bl2.c
            ${STM_COMMON_DIR}/hal/provision/otp_provision.c
            ${STM_COMMON_DIR}/hal/provision/nvm_init.c
            ${STM_COMMON_DIR}/hal/provision/nvmcnt_init.c
    )
endif()

# Install files into secure build directory /api_ns
install(FILES
    ${NUCLEO-U3C5ZI-Q_DIR}/partition/flash_layout.h
    ${NUCLEO-U3C5ZI-Q_DIR}/partition/region_defs.h
    DESTINATION ${CMAKE_INSTALL_PREFIX}
)

# Create image_macros_to_preprocess_bl2.c file from variable (BL2_PREPROCESSING) updated into STM32U3xx CMakeLists.txt file included at the begining of this file
set (BL2_FILE_TO_PREPROCESS ${CMAKE_CURRENT_BINARY_DIR}/image_macros_to_preprocess_bl2.c)
file(WRITE ${BL2_FILE_TO_PREPROCESS} ${BL2_PREPROCESSING})

# Install image_macros_to_preprocess_bl2.c into secure build directory /api_ns
install(FILES
    ${BL2_FILE_TO_PREPROCESS}
    DESTINATION ${CMAKE_INSTALL_PREFIX}
)

if(CMAKE_TXT_DEBUG)
message(STATUS "#################>>> nucleo_u3c5zi_q : Platform defs")
message(STATUS "#################>>> STM_COMMON_DIR = ${STM_COMMON_DIR}")
message(STATUS "#################>>> NS_TARGET_NAME = ${NS_TARGET_NAME}")
message(STATUS "#################>>> CMAKE_INSTALL_PREFIX = ${CMAKE_INSTALL_PREFIX}")
message(STATUS "#################>>> CMAKE_CURRENT_BINARY_DIR = ${CMAKE_CURRENT_BINARY_DIR}")
endif()

################# Install platform files for NS build #################

# Note INSTALL_PLATFORM_NS_DIR is secure build directory /api_ns/platform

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

install(FILES
    ${NUCLEO-U3C5ZI-Q_DIR}/partition/region_defs.h
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/partition
)

if(CMAKE_TXT_DEBUG)
message(STATUS "#################>>> nucleo_u3c5zi_q : Install platform files for NS build")
message(STATUS "#################>>> TARGET_PLATFORM_PATH = ${TARGET_PLATFORM_PATH}")
message(STATUS "#################>>> INSTALL_PLATFORM_NS_DIR = ${INSTALL_PLATFORM_NS_DIR}")
endif()



# Install a flash_layout.h header file that consider STM32_FLASH_LAYOUT_BEGIN_OFFSET
# TF-M was built with.
install(FILES
    ${NUCLEO-U3C5ZI-Q_DIR}/partition/flash_layout.h
    DESTINATION ${INSTALL_PLATFORM_NS_DIR}/partition/gen_layout
)
# Note CMAKE_BINARY_DIR is secure build directory /build-spe/

file(WRITE ${CMAKE_BINARY_DIR}/generated/platform/partition/flash_layout.h
  "#define STM32_FLASH_LAYOUT_BEGIN_OFFSET ${STM32_FLASH_LAYOUT_BEGIN_OFFSET}\n"
  "#include \"gen_layout/flash_layout.h\"\n"
)


install(FILES       ${CMAKE_BINARY_DIR}/generated/platform/partition/flash_layout.h
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/partition)

# Note PLATFORM_DIR is /trusted-firmware-m/platform/

install(DIRECTORY   ${PLATFORM_DIR}/ext/common
                    ${PLATFORM_DIR}/ext/driver
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/ext)

# Install test configs
# Note TARGET_PLATFORM_PATH is /trusted-firmware-m/platform/ext/target/stm/nucleo_u3c5zi_q
# There is one file that contains Target for PSA API Tests which is stm32u3 for the current platform
install(DIRECTORY   ${TARGET_PLATFORM_PATH}/tests
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})


if(CMAKE_TXT_DEBUG)
message(STATUS "#################>>> nucleo_u3c5zi_q : Install a flash_layout.h")
message(STATUS "#################>>> INSTALL_PLATFORM_NS_DIR = ${INSTALL_PLATFORM_NS_DIR}")
message(STATUS "#################>>> CMAKE_BINARY_DIR = ${CMAKE_BINARY_DIR}")
endif()

# Extract firmware and OTP binary image files
# tfm_s is splitted into 2 parts the OTP (Data) the fmw the executable
if(CMAKE_C_COMPILER_ID STREQUAL GNU)
get_target_property(tfm_s_bin_dir tfm_s RUNTIME_OUTPUT_DIRECTORY)

set(tfm_s_split_out
    ${tfm_s_bin_dir}/tfm_s_fmw.bin
    ${tfm_s_bin_dir}/tfm_s_otp.bin
)

add_custom_target(tfm_s_fmw ALL SOURCES ${tfm_s_split_out})

add_custom_command(
  OUTPUT ${tfm_s_split_out}
  DEPENDS tfm_s_bin
  COMMAND ${CMAKE_OBJCOPY} --remove-section .BL2_OTP -O binary $<TARGET_FILE:tfm_s> ${tfm_s_bin_dir}/tfm_s_fmw.bin
  COMMAND ${CMAKE_OBJCOPY} --only-section .BL2_OTP -O binary $<TARGET_FILE:tfm_s> ${tfm_s_bin_dir}/tfm_s_otp.bin
)

if(CMAKE_TXT_DEBUG)
message(STATUS "#################>>> nucleo_u3c5zi_q")
message(STATUS "#################>>> CMAKE_OBJCOPY = ${CMAKE_OBJCOPY}")
endif()

endif()

if(CMAKE_TXT_DEBUG)
message(STATUS "#################>>> CMAKELISTS.TXT End of nucleo_u3c5zi_q")
endif()