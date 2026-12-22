/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef TFM_THIN_PSA_PLATFORM_HELPERS_H
#define TFM_THIN_PSA_PLATFORM_HELPERS_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef PLATFORM_INCLUDE_FILE
#include PLATFORM_INCLUDE_FILE
#endif

static inline void __platform_word_copy(uint32_t *dst, const uint32_t *src,
                                        size_t word_count)
{
#ifdef PLATFORM_WORD_COPY
    PLATFORM_WORD_COPY(dst, src, word_count);
#else
    memcpy(dst, src, word_count * sizeof(*src));
#endif
}

#endif /* TFM_THIN_PSA_PLATFORM_HELPERS_H */
