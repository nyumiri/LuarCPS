/*
 * CPS Kernel - CString Manipulation
 *
 * Copyright (c) 2026, LuarCPS Contributors.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 * 
 * This Software is Licensed by BSD 2-Clause License.
 * See Details on LICENSE file localized in Repository Root.
 * 
 */

#include <kernel/str.h>
#include <limits.h>

/* CString Auxiliar Functions */

static long int num10_stoi(const char *nptr, const char **endptr) {
    long int num = 0;
    size_t i = 0;
    int neg = 0;

    if (*nptr == '-') {
        neg = 1;
        i++;
    }
    
    while (*(nptr + i) >= '0' && *(nptr + i) <= '9') {
        int digit = (*(nptr + i) - '0');
        
        if (!neg && num > (LONG_MAX - digit) / 10) return LONG_MAX;
        if (neg && num > (-(LONG_MIN + digit)) / 10) return LONG_MIN;

        num = num * 10 + digit;
        i++;
    }

    if (endptr) *endptr = nptr + i;
    return num * (neg? -1 : 1);
}

static long int num16_stoi(const char *nptr, const char **endptr) {
    long int num = 0;
    int digit = 0;
    size_t i = 0;

    if (!(*nptr == '0' && (*(nptr + 1) == 'x' || *(nptr + 1) == 'X'))) {
        *endptr = nptr;
        return 0;
    }

    i += 2;
    
    while (
        (*(nptr + i) >= '0' && *(nptr + i) <= '9')
        || (*(nptr + i) >= 'A' && *(nptr + i) <= 'F')
        || (*(nptr + i) >= 'a' && *(nptr + i) <= 'f')
    ) {
        if (*(nptr + i) <= '9') digit = (*(nptr + i) - '0');
        else {
            if (*(nptr + i) <= 'F') digit = (*(nptr + i) - 'A') + 10;
            else digit = (*(nptr + i) - 'a') + 10;
        }

        if (num > (LONG_MAX - digit) / 16) return LONG_MAX;

        num = num * 16 + digit;
        i++;
    }

    if (endptr) *endptr = nptr + i;
    return num;
}

/* CString Functions */

size_t strlen(const char *str) {
    size_t len = 0;
    
    while (*str++) len++;
    return len;
}

long int strtol(const char *nptr, const char **endptr, int base) {
    long int result = 0;

    switch (base) {
        case 10:
            result = num10_stoi(nptr, endptr);
            break;
        case 16:
            result = num16_stoi(nptr, endptr);
            break;
        default:
            if (*nptr == '0' && (*(nptr + 1) == 'x' || *(nptr + 1) == 'X')) {
                result = num16_stoi(nptr, endptr);
            } else result = num10_stoi(nptr, endptr);
            break;
    }

    return result;
}