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

# MCXN94x SoC platform: the MCXN24x, MCXN52x, MCXN53x, MCXN54x, MCXN55x and
# MCXN94x devices, which all use the MCXN947 device drivers.
# Devices supported by the MCXN94x platform and their default part numbers.
# The device name matches the directory Native_Driver/<device>/. TF-M runs on
# CPU core 0 of these dual core devices.
set(NXP_SOC_SUPPORTED_DEVICES MCXN947 MCXN947T MCXN547 MCXN946)
set(NXP_DEFAULT_PART_MCXN947  MCXN947VDF)
set(NXP_DEFAULT_PART_MCXN947T MCXN947TVDF)
set(NXP_DEFAULT_PART_MCXN547  MCXN547VDF)
set(NXP_DEFAULT_PART_MCXN946  MCXN946VDF)
# Devices with 1 MB flash and 352 KB SRAM, they use a smaller flash layout
set(NXP_SOC_FLASH_1MB_DEVICES MCXN946)
set(NXP_DEVICE_CORE_SUFFIX    _cm33_core0)

if(NOT COMMAND nxp_device_setup)
    include(${CMAKE_CURRENT_LIST_DIR}/../nxp_device.cmake)
endif()
nxp_device_setup()

# Define serial port ID
add_definitions(-DSERIAL_PORT_TYPE_UART=1)
