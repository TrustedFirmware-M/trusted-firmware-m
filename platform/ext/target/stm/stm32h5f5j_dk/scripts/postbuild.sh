#!/usr/bin/env bash
#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
# Updates regression.sh and TFM_UPDATE.sh with the addresses of flash_layout.h
# for the direct boot flow (TF-M boots from SECBOOTADD, no BL2, no OEMiROT).
# arg1 is optional, it fixes compiler full path if present

# Absolute path to this script
SCRIPT=$(readlink -f $0)
# Absolute path this script
projectdir=`dirname $SCRIPT`
source $projectdir/preprocess.sh
# Compiler full name & path is passed as argument
compiler_full_path=
if [ $# -eq 1 ]; then
    compiler_full_path=$1
fi
file_to_preprocess=$projectdir/image_macros_to_preprocess.c
preprocessed_file=$projectdir/image_macros_preprocessed.c
regressionsh=$projectdir/regression.sh
updatesh=$projectdir/TFM_UPDATE.sh
stm_tool=$projectdir"/scripts/stm_tool.py"
echo preprocess file    ----- TF-M on H5F5 Without bl2 -----
preprocess $projectdir $file_to_preprocess $preprocessed_file $compiler_full_path

#determine/check python version command
cmd="python3"
$cmd --version  &> /dev/null
ret=$?
if [ $ret != 0 ]; then
  cmd="python"
  $cmd --version  &> /dev/null
  ret=$?
  if [ $ret != 0 ]; then
    echo "This script requires python 3.0 or greater"
    exit 1
  fi
  ver=$(python -V 2>&1 | sed 's/.* \([0-9]\).\([0-9]\).*/\1\2/')
  if [ "$ver" -lt "30" ]; then
    echo "This script requires python 3.0 or greater"
    exit 1
  fi
fi

# SECBOOTADD holds address bits [31:8]; watermarks are in 8 KB sectors
secbootadd_unit=0x100
flash_sector_size=0x2000

update()
{
  command=$cmd" "$stm_tool" flash --layout "$preprocessed_file" "$@
  $command >> $projectdir"/output.txt"
  if [ $? != 0 ]; then
    echo "postbuild.sh failed"
    echo $command
    exit 1
  fi
}

update -b secbootadd -m RE_S_CODE_ADDRESS -d $secbootadd_unit $regressionsh
update -b sec1_end -m RE_IMAGE_FLASH_SECURE_LAST_OFFSET -d $flash_sector_size $regressionsh
update -b s_code -m RE_S_CODE_ADDRESS $updatesh
update -b ns_code -m RE_NS_CODE_ADDRESS $updatesh
echo "regression.sh and TFM_UPDATE.sh updated"
