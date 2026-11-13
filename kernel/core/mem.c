#include <cps/mem.h>

int memcmp(const void *aptr, const void *bptr, size_t len) {
    const unsigned char *a = (const unsigned char*) aptr;
    const unsigned char *b = (const unsigned char*) bptr;

    for (size_t i = 0; i < len; i++) {
        if (a[i] < b[i]) return -1;
        if (b[i] < a[i]) return 1;
    }

    return 0;
}

void* memcpy(void *restrict dstptr, const void *restrict srcptr, size_t len) {
    const unsigned char *src = (const unsigned char*) srcptr;
    unsigned char *dst = (unsigned char*) dstptr;

    for (size_t i = 0; i < len; i++) dst[i] = src[i];
    return dstptr;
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

void* memset(void *dstptr, int value, size_t len) {
    unsigned char *dst = (unsigned char*) dstptr;
    
    for (size_t i = 0; i < len; i++) dst[i] = (unsigned char) value;
    return dstptr;
}