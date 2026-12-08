/*
 * CPS Kernel - Memory Manipulation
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

#ifndef CPS_MEMORY_H
#define CPS_MEMORY_H

#include <cps/types.h>

int memcmp(const void *s1, const void *s2, size_t n);

void *memcpy(void *__restrict dest, const void *__restrict src, size_t len);
void *memmove(void *dest, const void *src, size_t len);
void *memset(void *src, int value, size_t n);

#endif // CPS_MEMORY_H