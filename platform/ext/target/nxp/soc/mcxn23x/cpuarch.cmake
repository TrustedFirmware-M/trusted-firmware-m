#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2025-2026 NXP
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

# MCXN23x SoC platform: the MCXN235 and MCXN236 devices, which use the
# MCXN236 device drivers.
# Devices supported by the MCXN23x platform and their default part numbers.
# The device name matches the directory Native_Driver/<device>/.
set(NXP_SOC_SUPPORTED_DEVICES MCXN236)
set(NXP_DEFAULT_PART_MCXN236  MCXN236VDF)

if(NOT COMMAND nxp_device_setup)
    include(${CMAKE_CURRENT_LIST_DIR}/../nxp_device.cmake)
endif()
nxp_device_setup()

# Define serial port ID
add_definitions(-DSERIAL_PORT_TYPE_UART=1)
