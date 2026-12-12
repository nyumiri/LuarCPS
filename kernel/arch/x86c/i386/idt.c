/*
 * CPS Kernel - x86 Family Interrupt Descriptor Table - i386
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

#include <arch/x86c/idt.h>
#include <cps/types.h>

struct idt_entry {
    uint16_t offset_l;
    uint16_t segmt_c;
    uint8_t rsvd;
    uint8_t attr;
    uint16_t offsetH;
} __attribute__((packed));

static IDTEntry ientries[256];

struct idt_descriptor {
    uint16_t size;
    uint32_t addr;
} __attribute__((packed));

static IDTDescriptor idt_desc = {
    .size = (sizeof(IDTEntry) * 256) - 1,
    .addr = (uint32_t) &ientries
};

extern uint32_t _idt_table[];

static void _idt_declare(size_t i, uint32_t isrAddr, uint16_t segC, uint8_t attr) {
    IDTEntry* entry = &ientries[i];

    entry->offset_l = isrAddr & 0xFFFF;
    entry->segmt_c = segC;
    entry->attr = attr;
    entry->offsetH = (isrAddr >> 16) & 0xFFFF;
}

IDTDescriptor *cps_idt_make(void) {
    size_t i;
    
    // Mapped Exceptions & Interrupts
    for (i = 0; i < 20; i++) {
        if (i == 15) {
            _idt_declare(15, 0, 0, 0);
            continue;
        }
        _idt_declare(i, _idt_table[i], 0x08, 0x8E);
    }
    
    // Reserved
    for (i = 20; i < 32; i++) _idt_declare(i, 0, 0, 0);

    return &idt_desc;
}