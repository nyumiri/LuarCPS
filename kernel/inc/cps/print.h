/*
 * CPS Kernel - Kernel Print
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

#ifndef CPS_PRINT_H
#define CPS_PRINT_H

int kprintf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif // CPS_PRINT_H