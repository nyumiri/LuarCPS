/*
 * CPS Kernel - CString Manipulation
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

#ifndef CPS_STRING_H
#define CPS_STRING_H

#include <cps/types.h>

size_t strlen(const char *str);
long int strtol(const char *nptr, const char **endptr, int base);

#endif // CPS_STRING_H