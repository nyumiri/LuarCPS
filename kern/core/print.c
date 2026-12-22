/*
 * CPS Kernel - Kernel Printf Implementation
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

#include <kern/printb.h>
#include <cps/print.h>

#include <stdarg.h>

/* Macros */

/* %[flags][width][.precision][size][type] */
#define F_LJUST         1 << 0          // '-'
#define F_SIGN          1 << 1          // '+'
#define F_BLANK         1 << 2          // ' '
#define F_HASH          1 << 3          // '#'
#define F_ZERO          1 << 4          // '0'

#define F_CLEAR(flags)  \
    flags = flags & 0

/* Print Formater Backend */

struct printf_api {
    SSIZE (*putc)(char c);
    SSIZE (*puts)(const char *str);
    void (*flush)(void);
};

typedef struct printf_api PrintAPI;

static PrintAPI ptf_api = {0};

struct printf_ctx {
    const char *fmt;
    size_t written;
    
    char flags;
    size_t f_width;
    int precision;
};

typedef struct printf_ctx PrintCTX;

/* Internal Functions */

static inline int _printf_int(PrintCTX *ctx, PrintAPI *api, int value) {
    (void)ctx;

    size_t len = 0;
    int neg = 0;

    if (value < 0) {
        neg = 1;
        value *= -1;
    }

    int divider = 1;
    for (int i = value; i >= 10; i /= 10) {
        divider *= 10;
    }

    // TODO: Handle Width

    if (neg) {
        api->putc('-');
        len++;
    }

    for (int i = divider; i > 0; i /= 10) {
        char c = '0' + (value / i) % 10;
        api->putc(c);
        len++;
    }

    return len;
}

static inline int _printf_hex(PrintCTX *ctx, PrintAPI *api, uint32_t value) {
    (void)ctx;

    size_t len = 0;

    uint32_t divider = 1;
    for (uint32_t i = value; i >= 16; i /= 16) {
        divider *= 16;
    }

    // TODO: Handle Width, Flags

    for (uint32_t i = divider; i > 0; i /= 16) {
        uint32_t digit = (value / i) % 16;
        char c = '\0';
        
        if (digit < 10) c = '0' + digit;
        else c = 'a' + (digit - 10);
        api->putc(c);
        len++;
    }

    return len;
}

static inline int _printf_pointer(PrintCTX *ctx, PrintAPI *api, void *addr) {
    (void)ctx;
    
    if (!addr) {
        api->puts("(nil)");
        return 5;
    }
    
    size_t len = 0;
    uintptr_t value = (uintptr_t) addr;

    uintptr_t divider = 1;
    for (uintptr_t i = value; i >= 16; i /= 16) {
        divider *= 16;
    }

    // TODO: Handle Width, Flags
    api->puts("0x");
    len += 2;

    for (uintptr_t i = divider; i > 0; i /= 16) {
        uintptr_t digit = (value / i) % 16;
        char c = '\0';
        
        if (digit < 10) c = '0' + digit;
        else c = 'a' + (digit - 10);
        api->putc(c);
        len++;
    }

    return len;
}

static inline int _printf_parse(PrintCTX *ctx, PrintAPI *api, va_list args) {
    if (!ctx || !args) return -1;

    PrintCTX *c = ctx;
    if (!c->fmt) return -1;

    while(*c->fmt) {
        switch (*c->fmt) {
            case '%':
                switch (*(++c->fmt)) {
                    // TODO: Flags, Width, and Precision Parsing
                    case 's': {
                        const char *str = va_arg(args, const char *);
                        if (!str) str = "(null)";
                        c->fmt++;
                        SSIZE result = api->puts(str);
                        if (result < 0) break;
                        c->written += (size_t) result;
                        break;
                    }
                    case 'd': {
                        int value = va_arg(args, int);
                        c->fmt++;
                        c->written += _printf_int(c, api, value);
                        break;
                    }
                    case 'x':
                    case 'X': {
                        unsigned int value = va_arg(args, uint32_t);
                        c->fmt++;
                        c->written += _printf_hex(c, api, value);
                        break;
                    }
                    case 'p': {
                        void *addr = va_arg(args, void *);
                        c->fmt++;
                        c->written += _printf_pointer(c, api, addr);
                        break;
                    }
                    default:
                        api->putc(*(c->fmt++));
                        c->written++;
                        break;
                }

                continue;
            default:
                api->putc(*(c->fmt++));
                c->written++;
                continue;
        }
    }

    return c->written;
}

/* Public Functions */
void cps_set_kprintf_api(
    SSIZE (*putc)(char c), SSIZE (*puts)(const char *str),
    void (*flush)(void)
) {
    ptf_api.putc = putc;
    ptf_api.puts = puts;
    ptf_api.flush = flush;
}

int kprintf(const char *fmt, ...) {
    if (!fmt) return -1;

    PrintCTX ctx = {0};
    ctx.fmt = fmt;

    int result = 0;
    va_list args;
    
    va_start(args, fmt);
    if (ptf_api.putc && ptf_api.puts) 
        result = _printf_parse(&ctx, &ptf_api, args);
    va_end(args);
    
    if (ptf_api.flush) ptf_api.flush();
    return result;
}