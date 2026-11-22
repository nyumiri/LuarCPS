#include <cps/str.h>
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

// /* String Formater Auxiliar Functions */

// static int sformat_int(putc_cb callback, void *ctx, int num) {
//     int len = 0;

//     int digits = 0;
//     int n = num;

//     if (!n) digits = 1;
//     if (n < 0) {
//         callback('-', ctx);
//         n *= -1;
//     }
    
//     int i = n;
//     int divider = 1;

//     while (i > 0) { 
//         i /= 10;
//         digits++;
//     }
    
//     for (i = 0; i < digits - 1; i++) divider *= 10;

//     char cn = '\0';

//     while (divider > 0) {
//         cn = '0' + ((n / divider) % 10);
//         callback(cn, ctx);
//         len++;
//         divider /= 10;
//     }

//     return len;
// }

// static int sformat_hex(putc_cb callback, void *ctx, unsigned int num) {
//     int len = 0;

//     int digits = 0;
//     int n = num;

//     if (!n) digits = 1;
    
//     int i = n;
//     int divider = 1;

//     while (i > 0) { 
//         i /= 16;
//         digits++;
//     }
    
//     for (i = 0; i < digits - 1; i++) divider *= 16;

//     char cn = '\0';
//     callback('0', ctx);
//     callback('x', ctx);
//     len += 2;
//     while (divider > 0) {
//         int digit = (n / divider) % 16;
        
//         if (digit < 10) cn = '0' + digit;
//         else cn = 'a' + (digit - 10);

//         callback(cn, ctx);
//         len++;
//         divider /= 16;
//     }

//     return len;
// }

// static int sformat_str(putc_cb callback, void *ctx, const char *str) {
//     size_t len = 0;

//     while(*str) {
//         callback(*str++, ctx);
//         len++;
//     }
//     return len;
// }

// /* Print String Formater */

// int io_sformat(putc_cb callback, void *ctx, const char *fmt, va_list args) {
//     size_t len = 0;
    
//     while (*fmt) {
//         if (*fmt != '%') {
//             callback(*fmt, ctx);
//             fmt++; len++;
//             continue;
//         }
        
//         int n = 0; 
//         const char* str = NULL;

//         switch(*++fmt) {
//             case 'd':
//                 n = va_arg(args, int);
//                 len += sformat_int(callback, ctx, n);
//                 fmt++;
//                 continue;
//             case 'x':
//                 n = va_arg(args, unsigned int);
//                 len += sformat_hex(callback, ctx, n);
//                 fmt++;
//                 continue;
//             case 's':
//                 str = va_arg(args, const char*);
//                 len += sformat_str(callback, ctx, str);
//                 fmt++;
//                 continue;
//             default:
//                 callback(*fmt++, ctx);
//                 len++;
//                 continue;
//         }
//     }

//     return len;
// }