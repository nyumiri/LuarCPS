/*
 * CPS Kernel - CPU Architecture Init - x86 Family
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

#include <arch/init.h>

#include <arch/x86c/gdt.h>
#include <arch/x86c/idt.h>

#include <arch/x86c/i386/pic.h>

void cps_arch_init(void) {
    GDTDescriptor *gdt_desc = cps_gdt_make();
    cps_gdt_load(gdt_desc);

    IDTDescriptor *idt_desc = cps_idt_make();
    cps_idt_load(idt_desc);

    pic_remap(0x20, 0x28);
}
