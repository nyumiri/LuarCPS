/*
 * CPS Kernel - KPrintf Backend Conf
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

#ifndef CPS_PRINTB_H
#define CPS_PRINTB_H

#include <cps/types.h>

void cps_set_kprintf_api(
    SSIZE (*putc)(char c), SSIZE (*puts)(const char *str),
    void (*flush)(void)
);

#endif // CPS_PRINTB_H