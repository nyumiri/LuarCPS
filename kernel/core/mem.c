#include <cps/mem.h>

int memcmp(const void *__s1, const void *__s2, size_t __n) {
    const unsigned char *a = (const unsigned char*) __s1;
    const unsigned char *b = (const unsigned char*) __s2;

    for (size_t i = 0; i < __n; i++) {
        if (a[i] < b[i]) return -1;
        if (b[i] < a[i]) return 1;
    }

    return 0;
}

void* memcpy(void *__restrict __dest, const void *__restrict __src, size_t __n) {
    const unsigned char *src = (const unsigned char*) __src;
    unsigned char *dst = (unsigned char*) __dest;

    for (size_t i = 0; i < __n; i++) dst[i] = src[i];
    return __dest;
}

void* memmove(void *dstptr, const void *srcptr, size_t len) {
    const unsigned char *src = (const unsigned char*) srcptr;
    unsigned char *dst = (unsigned char*) dstptr;

    if (dst < src) {
        for (size_t i = 0; i < len; i++) dst[i] = src[i];
    } else {
        for (size_t i = len; i != 0; i--) dst[i - 1] = src[i - 1];
    }

    return dstptr;
}

void* memset(void *__s, int __c, size_t __n) {
    unsigned char *dst = (unsigned char*) __s;
    
    for (size_t i = 0; i < __n; i++) dst[i] = (unsigned char) __c;
    return __s;
}