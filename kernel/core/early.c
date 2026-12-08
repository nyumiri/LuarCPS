/*
 * CPS Kernel - Early Boot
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

#include <kernel/early.h>
#include <cps/hal/irq.h>

int cps_kern_early(uint32_t mbt_const, void *mbt_info) {
    (void) mbt_const;
    (void) mbt_info;

    cps_irq_enable();

    return 0;
}