/*
 * CPS Kernel - CPU Handler - i386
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

#include <cps/hal/cpu.h>
#include <cps/types.h>

/* GDT Handling */

struct gdt {
    uint16_t addr_end_l;
    uint16_t addr_begin_l;
    uint8_t addr_begin_m;
    uint8_t access;
    
    /* Circuits are expensive LOL */
    uint8_t addr_end_h_flgs;

    uint8_t addr_begin_h;
} __attribute__((packed));

typedef struct gdt GLTable;

struct gdt_desc {
    uint16_t size;
    uint32_t addr;
} __attribute__((packed));

typedef struct gdt_desc GlDescriptor;

static GLTable early_gltables[3] = {0};
static GlDescriptor early_gdt = {
    .addr = (uint32_t) &early_gltables,
    .size = 3 * sizeof(GLTable) - 1
};

extern void load_gdt(GlDescriptor *desc);

void gltable_declare(GLTable *table, uint32_t addr_begin, uint32_t addr_end, uint8_t access, uint8_t flags) {
    if (!table) return;

    table->addr_end_l = addr_end & 0xFFFF;
    table->addr_begin_l = addr_begin & 0xFFFF;
    table->addr_begin_m = (addr_begin >> 16) & 0xFF;
    table->access = access;

    table->addr_end_h_flgs = (addr_end >> 16) & 0x0F;
    table->addr_end_h_flgs |= (flags & 0x0F) << 4;
};

void early_gdt_bootstrap(void) {
    gltable_declare(&early_gltables[1], 0, 0xFFFFF, 0x9A, 0xC);
    gltable_declare(&early_gltables[2], 0, 0xFFFFF, 0x92, 0xC);
    
    load_gdt(&early_gdt);
}

/* IDT Handling */

struct idt {
    uint16_t offset_l;
    uint16_t seg;
    uint8_t resv;
    uint8_t attr;
    uint16_t offset_h;
} __attribute__((packed));

typedef struct idt IrTable;

struct idt_desc {
    uint16_t size;
    uint32_t addr;
} __attribute__((packed));

typedef struct idt_desc IrDescriptor;

static IrTable irq_vectors[256] = {0};
static IrDescriptor idt_desc = {
    .addr = (uint32_t) &irq_vectors,
    .size = 32 * sizeof(IrTable) - 1
};

extern uint32_t ex_entries[];

extern void load_idt(IrDescriptor *desc);

void irq_declare(IrTable *vector, uint32_t addr, uint16_t segment, uint8_t attr) {
    vector->offset_l = addr & 0xFFFF;
    vector->offset_h = (addr >> 16) & 0xFFFF;
    
    vector->seg = segment;
    vector->attr = attr;
    vector->resv = 0;
}

void early_idt_bootstrap(void) {
    for (size_t i = 0; i < 20; i++) {
        if (i == 15) continue;
        irq_declare(&irq_vectors[i], ex_entries[i], 0x8, 0x8E);
    }

    load_idt(&idt_desc);
}

/* Public Functions */

void cps_cpu_early_init(void) {
    early_gdt_bootstrap();
    early_idt_bootstrap();
}

void cps_cpu_halt(void) { 
    __asm__ volatile("hlt"); 
};