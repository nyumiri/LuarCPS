/*
 * CPS Kernel - x86 Family Global Descriptor Table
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

#ifndef CPS_GDT_H
#define CPS_GDT_H

typedef struct gdt_entry GDTEntry;
typedef struct gdt_descriptor GDTDescriptor;

GDTDescriptor *cps_gdt_make(void);
void cps_gdt_load(GDTDescriptor *gdt_desc);

#endif // CPS_GDT_H