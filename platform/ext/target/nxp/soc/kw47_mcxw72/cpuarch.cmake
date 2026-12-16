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

# KW47/MCXW72 SoC platform: the KW47 and MCXW72 devices, which use the same
# silicon and the same device drivers.
# Devices supported by the KW47/MCXW72 platform and their default part numbers.
# The device name matches the directory Native_Driver/<device>/. TF-M runs on
# CPU core 0 of these dual core devices.
set(NXP_SOC_SUPPORTED_DEVICES  MCXW727C KW47B42ZB7)
set(NXP_DEFAULT_PART_MCXW727C   MCXW727CMFTA)
set(NXP_DEFAULT_PART_KW47B42ZB7 KW47B42ZB7AFTA)
set(NXP_DEVICE_CORE_SUFFIX      _cm33_core0)

if(NOT COMMAND nxp_device_setup)
    include(${CMAKE_CURRENT_LIST_DIR}/../nxp_device.cmake)
endif()
nxp_device_setup()

# Peripheral register headers of the device, as in the MCUX SDK: periph6 for
# the KW47 devices, periph3 for the MCXW72 devices.
if(NXP_DEVICE MATCHES "^KW47")
    set(NXP_DEVICE_PERIPH_DIR periph6)
else()
    set(NXP_DEVICE_PERIPH_DIR periph3)
endif()

# Define serial port ID
add_definitions(-DSERIAL_PORT_TYPE_UART=1)
