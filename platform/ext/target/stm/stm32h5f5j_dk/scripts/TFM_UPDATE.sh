#!/usr/bin/env bash
#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
# Programs the TF-M Secure and Non-Secure images of the direct boot flow.
# arg1 is optional, it is the ST-LINK serial number

echo "TFM UPDATE started"
sn_option=""
if [ $# -eq 1 ]; then
  sn_option="sn=$1"
fi
# Absolute path to this script
SCRIPT=$(readlink -f $0)
SCRIPTPATH=`dirname $SCRIPT`
# copy tfm_ns.bin
if [ -f $SCRIPTPATH/../../build_ns/bin/tfm_ns.bin ]; then
  cp $SCRIPTPATH/../../build_ns/bin/tfm_ns.bin $SCRIPTPATH/bin
fi

BINPATH="$SCRIPTPATH/bin"

PATH="/C/Program Files/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/":$PATH
stm32programmercli="STM32_Programmer_CLI"
# part updated by postbuild.sh according to flash_layout.h
s_code=
ns_code=

connect="-c port=SWD ap=1 ${sn_option} mode=UR"

echo "Write TFM Secure"
$stm32programmercli $connect -d $BINPATH/tfm_s.bin $s_code -v
echo "TFM Secure Written"
echo "Write TFM NonSecure"
$stm32programmercli $connect -d $BINPATH/tfm_ns.bin $ns_code -v -rst
echo "TFM NonSecure Written"
echo "TFM_UPDATE Done"
