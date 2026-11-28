#ifndef CPS_MEMORY_H
#define CPS_MEMORY_H

#include <cps/types.h>

int memcmp(const void *__s1, const void *__s2, size_t __n);

void *memcpy(void *__restrict __dest, const void *__restrict __src, size_t __n);
void *memmove(void *__dest, const void *__src, size_t __n);
void *memset(void *__s, int __c, size_t __n);

#endif // CPS_MEMORY_H