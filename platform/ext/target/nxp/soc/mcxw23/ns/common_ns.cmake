#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2025 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Common NS platform build description for the NXP MCXW23 SoC family.
# It is installed next to the board ns/CMakeLists.txt, which sets
# NXP_STARTUP_FILE and includes this file. NXP_DEVICE is set by the
# installed cpuarch.cmake.

add_library(platform_ns)

target_compile_definitions(platform_ns
    PUBLIC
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
        Driver_USART.c
        Native_Driver/${NXP_DEVICE}/system_${NXP_DEVICE}.c
        Native_Driver/drivers/fsl_clock.c
        Native_Driver/drivers/fsl_power.c
        Native_Driver/drivers/fsl_reset.c
        Native_Driver/drivers/fsl_system.c
        Native_Driver/drivers/common/fsl_common.c
        Native_Driver/drivers/common/fsl_common_arm.c
        Native_Driver/drivers/ctimer/fsl_ctimer.c
        Native_Driver/drivers/flexcomm/i2c/fsl_i2c.c
        Native_Driver/drivers/flexcomm/spi/fsl_spi.c
        Native_Driver/drivers/flexcomm/usart/fsl_usart.c
        Native_Driver/drivers/flexcomm/fsl_flexcomm.c
        Native_Driver/drivers/lpc_gpio/fsl_gpio.c
        Native_Driver/utilities/assert/fsl_assert.c
        Native_Driver/utilities/debug_console/fsl_debug_console.c
        Native_Driver/components/lists/fsl_component_generic_list.c
        Native_Driver/components/serial_manager/fsl_component_serial_manager.c
        Native_Driver/components/serial_manager/fsl_component_serial_port_uart.c
        Native_Driver/utilities/str/fsl_str.c
        Native_Driver/components/uart/fsl_adapter_usart.c
        $<$<BOOL:${TFM_PARTITION_PLATFORM}>:plat_test.c>
)


target_include_directories(platform_ns
    PUBLIC
        include
        ext/cmsis/Include
        ext/cmsis/Include/m-profile
        ext/common
        Device/Include
        Device/Config
        Native_Driver/${NXP_DEVICE}
        Native_Driver/periph4
        Native_Driver/drivers
        Native_Driver/drivers/lpc_iocon
        Native_Driver/drivers/common
        Native_Driver/drivers/ctimer
        Native_Driver/drivers/flexcomm/i2c
        Native_Driver/drivers/flexcomm/spi
        Native_Driver/drivers/flexcomm/usart
        Native_Driver/drivers/flexcomm
        Native_Driver/drivers/lpc_gpio
        Native_Driver/utilities/assert
        Native_Driver/utilities/debug_console
        Native_Driver/components/lists
        Native_Driver/components/serial_manager
        Native_Driver/utilities/str
        Native_Driver/components/uart
        partition
)

# Include region_defs.h and flash_layout.h
target_include_directories(platform_region_defs
    INTERFACE
        partition
)
