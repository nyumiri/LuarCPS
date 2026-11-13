#ifndef CPS_MEMORY_H
#define CPS_MEMORY_H

#include <cps/types.h>

int memcmp(const void *, const void *, size_t);

void* memcpy(void *__restrict__, const void *__restrict__, size_t);
void* memmove(void *, const void *, size_t);
void* memset(void *, int, size_t);

#endif // CPS_MEMORY_H