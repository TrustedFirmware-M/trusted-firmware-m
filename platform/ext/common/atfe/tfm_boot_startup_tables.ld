/*
 * Copyright The TrustedFirmware-M Contributors
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * Include inside a FLASH output section.
 * The copied/zeroed sections must have four-byte-aligned addresses and sizes.
 */

. = ALIGN(4);
__copy_table_start__ = .;
#ifdef TFM_BOOT_COPY_SHARED_SYMBOLS
LONG (LOADADDR(.tfm_shared_symbols))
LONG (ADDR(.tfm_shared_symbols))
LONG (SIZEOF(.tfm_shared_symbols) / 4)
#endif
LONG (LOADADDR(.data))
LONG (ADDR(.data))
LONG (SIZEOF(.data) / 4)
__copy_table_end__ = .;

. = ALIGN(4);
__zero_table_start__ = .;
LONG (ADDR(.bss))
LONG (SIZEOF(.bss) / 4)
__zero_table_end__ = .;
