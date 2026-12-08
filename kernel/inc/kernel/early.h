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

#ifndef CPS_EARLY_H
#define CPS_EARLY_H

#include <cps/types.h>

int cps_kern_early(uint32_t mbt_const, void *mbt_info);

#endif // CPS_EARLY_H