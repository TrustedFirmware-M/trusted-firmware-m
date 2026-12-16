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

# KW45/MCXW71 SoC platform: the KW45 and MCXW71 devices, which use the same
# silicon and the same device drivers.
# Devices supported by the KW45/MCXW71 platform and their default part numbers.
# The device name matches the directory Native_Driver/<device>/.
set(NXP_SOC_SUPPORTED_DEVICES  MCXW716C MCXW716A KW45B41Z83)
set(NXP_DEFAULT_PART_MCXW716C   MCXW716CMFTA)
set(NXP_DEFAULT_PART_MCXW716A   MCXW716AMFTA)
set(NXP_DEFAULT_PART_KW45B41Z83 KW45B41Z83AFTA)

if(NOT COMMAND nxp_device_setup)
    include(${CMAKE_CURRENT_LIST_DIR}/../nxp_device.cmake)
endif()
nxp_device_setup()

# Peripheral register headers of the device, as in the MCUX SDK: periph7 for
# the KW45 devices, periph2 for the MCXW71 devices.
if(NXP_DEVICE MATCHES "^KW45")
    set(NXP_DEVICE_PERIPH_DIR periph7)
else()
    set(NXP_DEVICE_PERIPH_DIR periph2)
endif()

# Define serial port ID
add_definitions(-DSERIAL_PORT_TYPE_UART=1)
