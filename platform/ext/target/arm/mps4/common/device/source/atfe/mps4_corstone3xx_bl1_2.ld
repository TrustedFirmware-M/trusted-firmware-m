;/*
; * Copyright (c) 2021-2024, 2026 Arm Limited and/or its affiliates <open-source-office@arm.com>
; *
; * Licensed under the Apache License, Version 2.0 (the "License");
; * you may not use this file except in compliance with the License.
; * You may obtain a copy of the License at
; *
; *     http://www.apache.org/licenses/LICENSE-2.0
; *
; * Unless required by applicable law or agreed to in writing, software
; * distributed under the License is distributed on an "AS IS" BASIS,
; * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
; * See the License for the specific language governing permissions and
; * limitations under the License.
; *
; *
; * This file is derivative of gcc/mps4_corstone3xx_bl1_2.ld
; */

/* Linker script to configure memory regions. */
/* This file will be run trough the pre-processor. */

#include "region_defs.h"

MEMORY
{
    FLASH (rx)  : ORIGIN = BL1_2_CODE_START, LENGTH = BL1_2_CODE_SIZE
    RAM   (rwx) : ORIGIN = BL1_2_DATA_START, LENGTH = BL1_2_DATA_SIZE
}

ENTRY(Reset_Handler)

SECTIONS
{
    .text :
    {
        __vectors_start = .;
        KEEP(*(.vectors))
        __vectors_end = .;

        *(.text*)

#include "atfe/tfm_boot_startup_tables.ld"

        *(.rodata*)
    } > FLASH

    .ARM.extab :
    {
        *(.ARM.extab*)
    } > FLASH

    __exidx_start = .;
    .ARM.exidx :
    {
        *(.ARM.exidx*)
    } > FLASH

    __etext = ALIGN(4);

    .tfm_bl2_shared_data (NOLOAD) : ALIGN(32)
    {
        . += BOOT_TFM_SHARED_DATA_SIZE;
    } > RAM

    . = BL1_2_DATA_START;
    Image$$BL1_2_ER_DATA_START$$Base = .;

    /* The startup routine copies .data in 32-bit words. */
    .data : AT (__etext) ALIGN(4)
    {
        *(.data*)
        . = ALIGN(4);
    } > RAM
    __data_start = ADDR(.data);
    __data_source = LOADADDR(.data);
    __data_size = SIZEOF(.data);

    .bss (NOLOAD) : ALIGN(4)
    {
        *(.bss*)
        . = ALIGN(4);
        __tls_base = . ;                /* to satisfy crt0 */
    } > RAM
    /* picolibc puts the thread pointer this far below the TLS block */
    PROVIDE(__arm32_tls_tcb_offset = 8);
    __bss_start = ADDR(.bss);
    __bss_size = SIZEOF(.bss);

    .msp_stack (NOLOAD) : ALIGN(32)
    {
        . += BL1_2_MSP_STACK_SIZE;
    } > RAM
    __stack_seal = ADDR(.msp_stack) + SIZEOF(.msp_stack) - 0x8;
    Image$$ARM_LIB_STACK$$ZI$$Base = ADDR(.msp_stack);
    Image$$ARM_LIB_STACK$$ZI$$Limit = __stack_seal;

    .heap (NOLOAD) : ALIGN(8)
    {
        . += BL1_2_HEAP_SIZE;
    } > RAM
    __heap_start = ADDR(.heap);
    __heap_end = ADDR(.heap) + SIZEOF(.heap);

    Image$$BL1_2_ER_DATA_LIMIT$$Base = .;

    Image$$BL1_1_ER_DATA_START$$Base = BL1_1_DATA_START;
    Image$$BL1_1_ER_DATA_LIMIT$$Base = BL1_1_DATA_START + BL1_1_DATA_SIZE;
}
