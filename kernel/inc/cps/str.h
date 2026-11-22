#ifndef CPS_STRING_H
#define CPS_STRING_H

#include <cps/types.h>
#include <stdarg.h>

typedef void (*putc_cb)(char c, void *ctx);

int io_sformat(putc_cb callback, void *ctx, const char *fmt, va_list args);

size_t strlen(const char *);
long int strtol(const char *nptr, const char **endptr, int base);

#endif // CPS_STRING_H