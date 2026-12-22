/*
 * CPS Kernel - Kernel Main Entrypoint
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

#include <kern/main.h>

void cps_kern_main(const CPSBootInfo *info) {
    (void)info;

    /* Test Exception IRQ */
    int div = 0;
    int oops = 67 / div;
}