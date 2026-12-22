/*
 * CPS Kernel - String Utils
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

#ifndef CPS_STR_H
#define CPS_STR_H

#include <cps/types.h>

size_t strlen(const char *str);
long int strtol(const char *nptr, const char **endptr, int base);

#endif // CPS_STR_H