# Description

This HowTo explains the BL2 activation / Deactivation

## Details

By default the TFM Boots on BL2 then the TFM then the Non secure application.
However, in case users need to include TFM in ST OEMiROT project, some options must be selected
Indeed OEMiRoT (Boot, Sec App, Non Sec App) contains Boot which is a BL2 like.
So to build a TFM compatible with OEMiROT,
BL2 must be deactivated and
TFM and NS Application must be located at the same address as the Sec and Non Sec applications in OEMiROT project

Note that for sure memory layout must be aligned between OEMiROT and TFM projects

## Modifications for TFM compatible with OEMiROT

First know where the TFM NVM OTP starts. Suppose it's 0x16000.

In \trusted-firmware-m\platform\ext\target\stm\nucleo_u3c5zi_q\config.cmake

Line set(BL2                                    ON          CACHE BOOL      "Whether to build BL2") : change to OFF
Line set(STM32_FLASH_LAYOUT_BEGIN_OFFSET        0            CACHE STRING    "Byte offset gap from flash begin TF-M resources are located") : change 0 to 0x16000

In \trusted-firmware-m\platform\ext\target\stm\nucleo_u3c5zi_q\partition\flash_layout.h
Line "define OEMiROT_COMPATIBILITY" : to be commented out


## Test TFM 

Build and run tests as usual, note only TFM and Non Sec applications are flashed (i.e. BL2 is not)


## For OEMiRoT part use the following files:
\build_s\api_ns\bin\tfm_s_fmw.bin : the TFM.bin
\build_s\api_ns\bin\tfm_s_otp.bin : the .bin file with NVOTP/PS/ITS

See HowTo use TFM in OEMiROT for more details about TFM integration in OEMiROT
