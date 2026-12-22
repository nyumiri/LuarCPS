/*
 * CPS Kernel - Memory Utils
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

#ifndef CPS_MEM_H
#define CPS_MEM_H

#include <cps/types.h>

int memcmp(const void *s1, const void *s2, size_t n);

void *memcpy(void *__restrict dest, const void *__restrict src, size_t len);
void *memmove(void *dest, const void *src, size_t len);
void *memset(void *src, int value, size_t n);

#endif // CPS_MEM_H