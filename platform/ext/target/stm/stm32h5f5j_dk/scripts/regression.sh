#!/usr/bin/env bash
#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
# Erases the flash and sets the option bytes of the direct boot flow.
# The board must be in the OPEN product state. A board provisioned with
# OEMiROT must first be regressed with Debug Authentication (STM32CubeH5
# ROT_Provisioning/DA).
# arg1 is optional, it is the ST-LINK serial number

echo "Regression script started"

sn_option=""
if [ $# -eq 1 ]; then
  sn_option="sn=$1"
fi

PATH="/C/Program Files/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/":$PATH
stm32programmercli="STM32_Programmer_CLI"

# -------------------------------------------------------------------------
# Parameters (updated by postbuild.sh according to flash_layout.h)
# -------------------------------------------------------------------------
# Secure boot address, bits [31:8]
secbootadd=
# SECWM1_END value (last sector of the Secure image in bank 1)
sec1_end=

# Connection
connect="-c port=SWD ap=1 ${sn_option} mode=UR"
connect_no_reset="-c port=SWD ap=1 ${sn_option} mode=HotPlug"

# OB / Actions
tzen="-ob TZEN=0xB4"
remove_protect="-ob WRPSG11=0xFFFFFFFF WRPSG12=0xFFFFFFFF WRPSG21=0xFFFFFFFF WRPSG22=0xFFFFFFFF HDP1_STRT=1 HDP1_END=0 HDP2_STRT=1 HDP2_END=0 SECBOOT_LOCK=0xC3 SWAP_BANK=0 SRAM2_RST=0 SRAM2_ECC=0 BOOT_UBE=0xB4"
erase_all="-e all"
default_ob="-ob SECWM1_STRT=0 SECWM1_END=${sec1_end} SECWM2_STRT=0x7F SECWM2_END=0 SECBOOTADD=${secbootadd}"

# -------------------------------------------------------------------------
# Sequence
# -------------------------------------------------------------------------
echo "Enable TrustZone"
$stm32programmercli $connect $tzen

echo "Remove write and hide protections, erase all"
$stm32programmercli $connect $remove_protect $erase_all

echo "Set default OB (bank 1: Secure up to the end of the Secure image, bank 2: Non Secure, secure boot address)"
$stm32programmercli $connect $default_ob

echo "Regression script done"
