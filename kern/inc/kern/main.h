/*
 * CPS Kernel - Kernel Main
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

#ifndef CPS_KERN_MAIN_H
#define CPS_KERN_MAIN_H

#include <kern/btinfo.h>

void cps_kern_main(const CPSBootInfo *info);

#endif // CPS_KERN_MAIN_H