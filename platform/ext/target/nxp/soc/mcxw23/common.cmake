#-------------------------------------------------------------------------------
# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Common TF-M platform support for the NXP MCXW23 SoC family (MCXW235/MCXW236).
#
# Included from the CMakeLists.txt of each MCXW23 based board. Before the
# include, the board sets:
#   CMAKE_CURRENT_SOURCE_DIR - the board directory (project_template/ and
#                              config_tfm_target.h are taken from there)
#   NXP_STARTUP_FILE         - the board startup file
# NXP_DEVICE is set by the board cpuarch.cmake (see nxp/soc/nxp_device.cmake).

cmake_policy(SET CMP0076 NEW)

set(NXP_SOC_DIR ${CMAKE_CURRENT_LIST_DIR})
set(NXP_COMMON_DIR ${PLATFORM_DIR}/ext/target/nxp/common)

# select the NXP Drivers path. Else condition is expected to be used with zephyr
if (TFM_PLATFORM_NXP_HAL_FILE_PATH STREQUAL "LOCAL")
    set(NXP_HAL_FILE_PATH ${PLATFORM_DIR}/ext/target/nxp)
else()
    set(NXP_HAL_FILE_PATH ${TFM_PLATFORM_NXP_HAL_FILE_PATH})
endif()

Message("HAL_NXP path to be used: ${NXP_HAL_FILE_PATH}")

# SoC directory in the NXP driver path, with the same layout as NXP_SOC_DIR
file(RELATIVE_PATH NXP_SOC_REL_DIR ${PLATFORM_DIR}/ext/target/nxp ${NXP_SOC_DIR})
set(NXP_SOC_HAL_DIR ${NXP_HAL_FILE_PATH}/${NXP_SOC_REL_DIR})

# Shared by platform_s and platform_bl2.
set(NXP_PLATFORM_COMMON_INCLUDE_DIRS
    ${PLATFORM_DIR}/ext/target/nxp/common
    ${PLATFORM_DIR}/ext/target/nxp/common/CMSIS_Driver
    ${PLATFORM_DIR}/ext/target/nxp/common/Device/Config
    ${PLATFORM_DIR}/ext/target/nxp/common/Device/Include
    ${NXP_SOC_HAL_DIR}/Native_Driver/drivers
    ${NXP_SOC_HAL_DIR}/Native_Driver/${NXP_DEVICE}
    ${NXP_SOC_HAL_DIR}/Native_Driver/periph4
    ${NXP_HAL_FILE_PATH}/common/Native_Driver
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/casper
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/common
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/ctimer
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/flexcomm
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/flexcomm/i2c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/flexcomm/spi
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/flexcomm/usart
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/hashcrypt
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/lpc_gpio
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/lpc_iocon
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/trng
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/utilities/assert
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/utilities/debug_console
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/lists
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/rng
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/serial_manager
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/utilities/str
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/uart
)

set(NXP_PLATFORM_COMMON_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/project_template/s/board.c
    ${CMAKE_CURRENT_SOURCE_DIR}/project_template/s/clock_config.c
    ${CMAKE_CURRENT_SOURCE_DIR}/project_template/s/pin_mux.c
    ${NXP_SOC_HAL_DIR}/Native_Driver/${NXP_DEVICE}/system_${NXP_DEVICE}.c
    ${NXP_SOC_HAL_DIR}/Native_Driver/drivers/fsl_clock.c
    ${NXP_SOC_HAL_DIR}/Native_Driver/drivers/fsl_power.c
    ${NXP_SOC_HAL_DIR}/Native_Driver/drivers/fsl_reset.c
    ${NXP_SOC_HAL_DIR}/Native_Driver/drivers/fsl_rom_api.c
    ${NXP_SOC_HAL_DIR}/Native_Driver/drivers/fsl_system.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/casper/fsl_casper.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/common/fsl_common.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/common/fsl_common_arm.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/ctimer/fsl_ctimer.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/flexcomm/i2c/fsl_i2c.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/flexcomm/spi/fsl_spi.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/flexcomm/usart/fsl_usart.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/flexcomm/fsl_flexcomm.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/hashcrypt/fsl_hashcrypt.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/lpc_gpio/fsl_gpio.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/drivers/trng/fsl_trng.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/utilities/assert/fsl_assert.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/utilities/debug_console/fsl_debug_console.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/lists/fsl_component_generic_list.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/rng/fsl_adapter_trng.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/serial_manager/fsl_component_serial_manager.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/serial_manager/fsl_component_serial_port_uart.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/utilities/str/fsl_str.c
    ${NXP_HAL_FILE_PATH}/common/Native_Driver/components/uart/fsl_adapter_usart.c
)

#========================= Platform region defs ===============================#
target_include_directories(platform_region_defs
    INTERFACE
        ${NXP_SOC_DIR}/partition
)

#========================= Platform common defs ===============================#

# Specify the location of platform specific build dependencies.
target_sources(tfm_s
    PRIVATE
        ${NXP_STARTUP_FILE}
)
target_add_scatter_file(tfm_s
    $<$<C_COMPILER_ID:ARMClang>:${CMAKE_BINARY_DIR}/generated/platform/ext/common/armclang/tfm_common_s.sct>
    $<$<C_COMPILER_ID:GNU>:${CMAKE_BINARY_DIR}/generated/platform/ext/common/gcc/tfm_common_s.ld>
    $<$<C_COMPILER_ID:IAR>:${CMAKE_BINARY_DIR}/generated/platform/ext/common/iar/tfm_common_s.icf>
)

if(BL2)
    target_sources(bl2
        PRIVATE
            ${NXP_STARTUP_FILE}
    )
    target_add_scatter_file(bl2
            $<$<C_COMPILER_ID:ARMClang>:${PLATFORM_DIR}/ext/common/armclang/tfm_common_bl2.sct>
            $<$<C_COMPILER_ID:GNU>:${PLATFORM_DIR}/ext/common/gcc/tfm_common_bl2.ld>
            $<$<C_COMPILER_ID:IAR>:${PLATFORM_DIR}/ext/common/iar/tfm_common_bl2.icf>
    )
endif()

#========================= Platform Secure ====================================#
if(CONFIG_TFM_INCLUDE_STDLIBC AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
    target_compile_definitions(tfm_s
        PRIVATE
            TFM_COPY_ZERO_TABLES_REQUIRED
    )
endif()

if(PLATFORM_USE_TFM_FAULT_HANDLERS)
    target_compile_definitions(platform_s
        PRIVATE
            CONFIG_TFM_BUILDING_SPE
    )
endif()

set(HARDENING_COMPILE_DEFINITION "HARDENING_MACROS_ENABLED")
if (DEFINED USE_HARDENED_PLATFORM_INIT)
    if(NOT ${USE_HARDENED_PLATFORM_INIT})
        set(HARDENING_COMPILE_DEFINITION "")
    endif()
endif()

target_compile_definitions(platform_s
    PUBLIC
        ${HARDENING_COMPILE_DEFINITION}
)

target_compile_options(platform_s
    PUBLIC
        ${COMPILER_CMSE_FLAG}
)

target_include_directories(platform_s
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/project_template/s
        ${NXP_SOC_DIR}
        ${NXP_SOC_DIR}/Device/Include
        ${NXP_SOC_DIR}/partition
        ${PLATFORM_DIR}/ext/target/arm/drivers/mpu/armv8m
        ${NXP_PLATFORM_COMMON_INCLUDE_DIRS}
)

target_sources(platform_s
    INTERFACE
        $<$<STREQUAL:"${TFM_FIH_PROFILE}","HIGH">:${PLATFORM_DIR}/ext/common/template/tfm_fih_platform.c>
    PRIVATE
        ${NXP_COMMON_DIR}/CMSIS_Driver/Driver_Flash_mcxw23.c
        ${NXP_COMMON_DIR}/CMSIS_Driver/Driver_USART.c
        ${PLATFORM_DIR}/ext/target/arm/drivers/mpu/armv8m/mpu_armv8m_drv.c
        ${NXP_PLATFORM_COMMON_SOURCES}
        $<$<BOOL:${TFM_PARTITION_PLATFORM}>:${PLATFORM_DIR}/ext/target/nxp/common/plat_test.c>
        $<$<BOOL:${TFM_PARTITION_PLATFORM}>:${PLATFORM_DIR}/ext/target/nxp/common/services/src/tfm_platform_system.c>
)

target_link_libraries(platform_s
    PRIVATE
    # For attest HAL strnlen
        tfm_sprt
)

# GNU ld has some strange behaviour to do with weak functions, and does not deal
# well with strong functions in static libraries overriding weak functions in
# object files. For this reason, the file hardware_init is linked directly to
# the s binary as an object file. This issue does not affect armclang, but the
# fix is compatible.
target_sources(tfm_s
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/project_template/s/hardware_init.c
)

#========================= Platform BL2 =======================================#
if(BL2)

    target_include_directories(platform_bl2
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_SOURCE_DIR}/project_template/bl2
            ${CMAKE_CURRENT_SOURCE_DIR}/project_template/s
            ${NXP_SOC_DIR}
            ${NXP_SOC_DIR}/Device/Include
            ${NXP_SOC_DIR}/partition
            ${NXP_PLATFORM_COMMON_INCLUDE_DIRS}
    )

    target_sources(platform_bl2
        PRIVATE
            ${NXP_PLATFORM_COMMON_SOURCES}
            ${NXP_COMMON_DIR}/CMSIS_Driver/Driver_Flash_mcxw23.c
            ${NXP_COMMON_DIR}/CMSIS_Driver/Driver_USART.c
    )

    # GNU ld has some strange behaviour to do with weak functions, and does not deal
    # well with strong functions in static libraries overriding weak functions in
    # object files. For this reason, the file hardware_init is linked directly to
    # the s binary as an object file. This issue does not affect armclang, but the
    # fix is compatible.
    target_sources(bl2
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/project_template/bl2/hardware_init.c
    )
endif()

#========================= tfm_spm ============================================#

target_sources(tfm_spm
    PRIVATE
        ${NXP_SOC_DIR}/target_cfg.c
        ${NXP_COMMON_DIR}/tfm_hal_isolation.c
        ${NXP_COMMON_DIR}/tfm_hal_platform.c
)

# If this is not added to the tfm_s it will not correctly override the weak
# default handlers declared in assembly, and will instead be discarded as they
# are not in use.
target_sources(tfm_s
    PRIVATE
        ${NXP_COMMON_DIR}/mpc_ppc_faults.c
)

#========================= Files for building NS side platform ================#

install(FILES       ${TARGET_PLATFORM_PATH}/project_template/s/board.c
                    ${TARGET_PLATFORM_PATH}/project_template/ns/hardware_init.c
                    ${TARGET_PLATFORM_PATH}/project_template/s/clock_config.c
                    ${TARGET_PLATFORM_PATH}/project_template/s/pin_mux.c
                    ${NXP_COMMON_DIR}/CMSIS_Driver/Driver_USART.c
                    ${NXP_COMMON_DIR}/CMSIS_Driver/Driver_Flash_mcxw23.c
                    $<$<BOOL:${TFM_PARTITION_PLATFORM}>:${PLATFORM_DIR}/ext/target/nxp/common/plat_test.c>
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})

install(DIRECTORY   ${NXP_COMMON_DIR}/Device
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})

install(DIRECTORY   ${NXP_SOC_DIR}/Device
                    ${TARGET_PLATFORM_PATH}/Device
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})


install(DIRECTORY   ${NXP_HAL_FILE_PATH}/common/Native_Driver
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})
install(DIRECTORY   ${NXP_SOC_HAL_DIR}/Native_Driver
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})

install(FILES       ${TARGET_PLATFORM_PATH}/project_template/ns/app.h
                    ${TARGET_PLATFORM_PATH}/project_template/s/board.h
                    ${TARGET_PLATFORM_PATH}/project_template/s/clock_config.h
                    ${TARGET_PLATFORM_PATH}/project_template/s/pin_mux.h
                    ${TARGET_PLATFORM_PATH}/config_tfm_target.h
                    ${NXP_SOC_DIR}/target_cfg.h
                    ${NXP_SOC_DIR}/tfm_peripherals_def.h
                    ${NXP_COMMON_DIR}/target_cfg_common.h
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/include)

install(DIRECTORY   ${NXP_SOC_DIR}/partition
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})

install(FILES       ${PLATFORM_DIR}/ext/common/gcc/tfm_common_ns.ld
                    ${PLATFORM_DIR}/ext/common/armclang/tfm_common_ns.sct
                    ${PLATFORM_DIR}/ext/common/iar/tfm_common_ns.icf
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/linker_scripts)

# The board ns/CMakeLists.txt includes the common NS build description.
install(FILES       ${TARGET_PLATFORM_PATH}/ns/CMakeLists.txt
                    ${NXP_SOC_DIR}/ns/common_ns.cmake
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})

# Paths relative to the board directory are not valid in the installed NS
# tree. Generate the NS cpuarch.cmake with the selected device. The board
# config.cmake only includes the common one, so install the common file
# directly.
nxp_device_install_ns(${NXP_SOC_DIR})

install(FILES       ${NXP_SOC_DIR}/config.cmake
        DESTINATION ${INSTALL_PLATFORM_NS_DIR})
