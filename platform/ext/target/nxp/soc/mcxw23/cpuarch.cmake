#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2025 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# cpuarch.cmake is used to set things that related to the platform that are both
# immutable and global, which is to say they should apply to any kind of project
# that uses this platform. In practise this is normally compiler definitions and
# variables related to hardware.

# Set architecture and CPU
set(TFM_SYSTEM_PROCESSOR cortex-m33)
set(TFM_SYSTEM_ARCHITECTURE armv8-m.main)

# Devices supported by the MCXW23 platform and their default part numbers.
# The device name matches the directory Native_Driver/<device>/.
set(NXP_SOC_SUPPORTED_DEVICES MCXW236)
set(NXP_DEFAULT_PART_MCXW236 MCXW236BIHNAR)

if(NOT COMMAND nxp_device_setup)
    include(${CMAKE_CURRENT_LIST_DIR}/../nxp_device.cmake)
endif()
nxp_device_setup()

add_definitions(-DTRNG0=TRNG)
add_definitions(-DTRNG0_IRQn=TRNG_IRQn)
# Define serial port ID
add_definitions(-DSERIAL_PORT_TYPE_UART=1)
