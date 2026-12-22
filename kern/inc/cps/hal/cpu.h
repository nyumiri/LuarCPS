/*
 * CPS Kernel - HAL CPU Handler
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

#ifndef CPS_HAL_CPU_H
#define CPS_HAL_CPU_H

void cps_cpu_early_init(void);

void cps_cpu_halt(void);

#endif // CPS_HAL_CPU_H