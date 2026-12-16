#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Common NS platform build description for the NXP KW47/MCXW72 SoC family.
# It is installed next to the board ns/CMakeLists.txt, which sets
# NXP_STARTUP_FILE and includes this file. NXP_DEVICE and
# NXP_DEVICE_PERIPH_DIR are set by the installed cpuarch.cmake.

add_library(platform_ns)

target_compile_definitions(platform_ns
    PUBLIC
        TFM_LPUART_FEATURE=1
        ${HARDENING_COMPILE_DEFINITION}
)

target_sources(platform_ns
    PUBLIC
        ${NXP_STARTUP_FILE}
    PRIVATE
        board.c
        hardware_init.c
        clock_config.c
        pin_mux.c
        Driver_LPUART.c
        Native_Driver/${NXP_DEVICE}/system_${NXP_DEVICE}${NXP_DEVICE_CORE_SUFFIX}.c
        Native_Driver/drivers/fsl_clock.c
        Native_Driver/drivers/common/fsl_common.c
        Native_Driver/drivers/common/fsl_common_arm.c
        Native_Driver/drivers/ccm32k/fsl_ccm32k.c
        Native_Driver/drivers/gpio/fsl_gpio.c
        Native_Driver/drivers/lptmr/fsl_lptmr.c
        Native_Driver/drivers/lpuart/fsl_lpuart.c
        Native_Driver/drivers/spc/fsl_spc.c
        Native_Driver/components/uart/fsl_adapter_lpuart.c
        Native_Driver/utilities/assert/fsl_assert.c
        Native_Driver/utilities/debug_console_lite/fsl_debug_console.c
        Native_Driver/utilities/str/fsl_str.c
        $<$<BOOL:${TFM_PARTITION_PLATFORM}>:plat_test.c>
)

target_include_directories(platform_ns
    PUBLIC
        include
        ext/cmsis/Include
        ext/cmsis/Include/m-profile
        ext/common
        Native_Driver
        Device/Include
        Device/Config
        Native_Driver/${NXP_DEVICE}
        Native_Driver/${NXP_DEVICE_PERIPH_DIR}
        Native_Driver/drivers
        Native_Driver/drivers/common
        Native_Driver/drivers/ccm32k
        Native_Driver/drivers/gpio
        Native_Driver/drivers/lptmr
        Native_Driver/drivers/lpuart
        Native_Driver/drivers/port
        Native_Driver/drivers/spc
        Native_Driver/drivers/trdc
        Native_Driver/components/uart
        Native_Driver/utilities/assert
        Native_Driver/utilities/debug_console_lite
        Native_Driver/utilities/str
        partition
)

# Include region_defs.h and flash_layout.h
target_include_directories(platform_region_defs
    INTERFACE
        partition
)
