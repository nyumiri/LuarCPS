/*
 * CPS Kernel - x86 Family Interrupt Service Routine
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

#ifndef ISR_HANDLER_H
#define ISR_HANDLER_H

typedef struct cps_int_frame CPSInterruptFrame;

void cps_isr_handler(CPSInterruptFrame* frame);

#endif // ISR_HANDLER_H