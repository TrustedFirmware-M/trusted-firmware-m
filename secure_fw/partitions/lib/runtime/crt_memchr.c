/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 */

#include <stddef.h>

void *memchr(const void *s, int c, size_t n)
{
    const unsigned char *p = (const unsigned char *)s;
    unsigned char uc = (unsigned char)c;
    size_t i;

    for (i = 0; i < n; i++) {
        if (p[i] == uc) {
            return (void *)&p[i];
        }
    }
    return NULL;
}
