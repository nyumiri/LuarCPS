/*
 * CPS Kernel - HAL Interrupt Layer - x86 Family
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

#include <cps/hal/irq.h>

void cps_irq_enable(void) { asm inline("sti"); }
void cps_irq_disable(void) { asm inline("cli"); }