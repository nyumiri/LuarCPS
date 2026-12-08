/*
 * CPS Kernel - x86 Family Interrupt Descriptor Table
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

#ifndef CPS_IDT_H
#define CPS_IDT_H

typedef struct idt_entry IDTEntry;
typedef struct idt_descriptor IDTDescriptor;

IDTDescriptor *cps_idt_make(void);
void cps_idt_load(IDTDescriptor *idt_desc);

#endif // CPS_IDT_H