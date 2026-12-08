/*
 * CPS Kernel - PIC Legacy Module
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

#ifndef CPS_PIC_LGY_H
#define CPS_PIC_LGY_H

#include <cps/types.h>

void pic_remap(uint8_t mst_offset, uint8_t slv_offset);
void pic_eoi(uint8_t irq);

#endif // CPS_PIC_LGY_H