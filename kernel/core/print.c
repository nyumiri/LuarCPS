/*
 * CPS Kernel - Kernel Print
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

#include <cps/print.h>

#include <cps/types.h>
#include <kernel/str.h>
#include <kernel/console.h>
#include <cps/hal/irq.h>

#include <stdarg.h>

// %[flags][width][.precision][size][type]

#define F_LJUST         1 << 0          // '-'
#define F_SIGN          1 << 1          // '+'
#define F_BLANK         1 << 2          // ' '
#define F_HASH          1 << 3          // '#'
#define F_ZERO          1 << 4          // '0'

#define F_CLEAR(flags)  \
    flags = flags & 0

/* Internal Print Formater Parser */

typedef struct printf_ctx_t PrintCTX;

struct printf_ctx_t {
    const char *fmt;
    size_t written;
    
    char flags;
    size_t f_width;
    int precision;
};

static inline int _printf_int(PrintCTX *ctx, int value) {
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
        cps_console_write("-", 1);
        len++;
    }

    for (int i = divider; i > 0; i /= 10) {
        char c = '0' + (value / i) % 10;
        cps_console_write(&c, 1);
        len++;
    }

    return len;
}

static inline int _printf_hex(PrintCTX *ctx, uint32_t value) {
    size_t len = 0;

    int divider = 1;
    for (uint32_t i = value; i >= 16; i /= 16) {
        divider *= 16;
    }

    // TODO: Handle Width, Flags

    for (int i = divider; i > 0; i /= 16) {
        uint32_t digit = (value / i) % 16;
        char c = '\0';
        
        if (digit < 10) c = '0' + digit;
        else c = 'a' + (digit - 10);
        cps_console_write(&c, 1);
        len++;
    }

    return len;
}

static inline int _printf_pointer(PrintCTX *ctx, void *addr) {
    if (!addr) {
        cps_console_write("(nil)", 5);
        return 5;
    }
    
    size_t len = 0;
    uintptr_t value = (uintptr_t) addr;

    int divider = 1;
    for (uintptr_t i = value; i >= 16; i /= 16) {
        divider *= 16;
    }

    // TODO: Handle Width, Flags
    cps_console_write("0x", 2);
    len += 2;

    for (int i = divider; i > 0; i /= 16) {
        uintptr_t digit = (value / i) % 16;
        char c = '\0';
        
        if (digit < 10) c = '0' + digit;
        else c = 'a' + (digit - 10);
        cps_console_write(&c, 1);
        len++;
    }

    return len;
}

static inline int _printf_parse(PrintCTX *ctx, va_list args) {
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
                        size_t len = strlen(str);
                        c->fmt++;
                        c->written += cps_console_write(str, len);
                        break;
                    }
                    case 'd': {
                        int value = va_arg(args, int);
                        c->fmt++;
                        c->written += _printf_int(c, value);
                        break;
                    }
                    case 'x':
                    case 'X': {
                        unsigned int value = va_arg(args, uint32_t);
                        c->fmt++;
                        c->written += _printf_hex(c, value);
                        break;
                    }
                    case 'p': {
                        void *addr = va_arg(args, void *);
                        c->fmt++;
                        c->written += _printf_pointer(c, addr);
                        break;
                    }
                    default:
                        cps_console_write(c->fmt++, 1);
                        c->written++;
                        break;
                }

                continue;
            default:
                cps_console_write(c->fmt++, 1);
                c->written++;
                continue;
        }
    }

    return c->written;
}

/* Print Functions */

int kprintf(const char *fmt, ...) {
    if (!fmt) return -1;

    PrintCTX ctx = {0};
    ctx.fmt = fmt;

    int result = 0;
    va_list args;
    
    cps_irq_disable();
    va_start(args, fmt);
    result = _printf_parse(&ctx, args);
    va_end(args);
    
    cps_console_flush();
    cps_irq_enable();
    return result;
}