/*
 * CPS Kernel - x86 Family Global Descriptor Table - i386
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

#include <arch/x86c/gdt.h>
#include <cps/types.h>

struct gdt_entry {
    uint16_t addr_limit_l;
    uint16_t addr_base_l;
    uint8_t addr_base_m;
    uint8_t accs;
    uint8_t shr_lmt_h_flgs;
    uint8_t addr_base_h;
} __attribute__((packed));

static GDTEntry gentries[3];

struct gdt_descriptor {
    uint16_t size;
    uint32_t addr;
} __attribute__((packed));

static GDTDescriptor gdt_d = {
    .addr = (uint32_t)&gentries,
    .size = (sizeof(GDTEntry) * 3 - 1)
};

static void _gdt_declare(
    size_t i, uint32_t base, uint32_t limit, 
    uint8_t access, uint8_t flags
) {
    GDTEntry *table = &gentries[i];

    table->addr_limit_l = limit & 0xFFFF;
    table->addr_base_l = base & 0xFFFF;
    table->addr_base_m = (base >> 16) & 0xFF;
    table->accs = access;
    table->shr_lmt_h_flgs = (limit >> 16) & 0x0F;
    table->shr_lmt_h_flgs |= (flags & 0x0F) << 4;
}

GDTDescriptor *cps_gdt_make(void) {
    _gdt_declare(0, 0, 0, 0, 0);
    _gdt_declare(1, 0, 0xFFFFF, 0x9A, 0xC);
    _gdt_declare(2, 0, 0xFFFFF, 0x92, 0xC);
    return &gdt_d;
}