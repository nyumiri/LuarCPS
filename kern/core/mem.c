/*
 * CPS Kernel - Memory Utils
 * 
 * Copyright (c) 2026, CPS Kernel Contributors.
 * All rights reserved.
 * 
 * SPDX-License-Identifier: BSD-2-Clause
 * 
 * This software is licensed under the BSD 2-Clause License.
 * See the LICENSE file in the root directory for details.
 *
 */

#include <cps/mem.h>

int memcmp(const void *s1, const void *s2, size_t n) {
    const unsigned char *a = (const unsigned char*) s1;
    const unsigned char *b = (const unsigned char*) s2;

    for (size_t i = 0; i < n; i++) {
        if (a[i] < b[i]) return -1;
        if (b[i] < a[i]) return 1;
    }

    return 0;
}

void *memcpy(void *__restrict dest, const void *__restrict src, size_t len) {
    const unsigned char *s = (const unsigned char*) src;
    unsigned char *d = (unsigned char*) dest;

    for (size_t i = 0; i < len; i++) d[i] = s[i];
    return dest;
}

void *memmove(void *dest, const void *src, size_t len) {
    const unsigned char *s = (const unsigned char*) src;
    unsigned char *d = (unsigned char*) dest;

    if (d < s) {
        for (size_t i = 0; i < len; i++) d[i] = s[i];
    } else {
        for (size_t i = len; i != 0; i--) d[i - 1] = s[i - 1];
    }

    return dest;
}

void *memset(void *src, int value, size_t n) {
    unsigned char *d = (unsigned char*) src;
    
    for (size_t i = 0; i < n; i++) d[i] = (unsigned char) value;
    return src;
}