/*
 * CPS Kernel - Kernel Printf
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

#ifndef CPS_PRINT_H
#define CPS_PRINT_H

int kprintf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif // CPS_PRINT_H