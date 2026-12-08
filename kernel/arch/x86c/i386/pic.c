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

#include <arch/x86c/i386/pic.h>
#include <arch/x86c/io.h>

#define PIC_MST_CMD 0x20
#define PIC_SLV_CMD 0xA0

#define IO_WAIT outb(0x80, 0)

static uint16_t pic_isr_get(void) {
    outb(PIC_MST_CMD, 0x0B);
    IO_WAIT;
    uint8_t mst_isr = inb(PIC_MST_CMD);

    outb(PIC_SLV_CMD, 0x0B);
    IO_WAIT;
    uint8_t slv_isr = inb(PIC_SLV_CMD);

    return (mst_isr | (slv_isr << 8));
}

void pic_remap(uint8_t mst_offset, uint8_t slv_offset) {
    // PIC ICW 1
    outb(PIC_MST_CMD, 0x11);
    IO_WAIT;
    
    outb(PIC_SLV_CMD, 0x11);
    IO_WAIT;

    // PIC ICW 2
    outb(PIC_MST_CMD + 1, mst_offset);
    IO_WAIT;

    outb(PIC_SLV_CMD + 1, slv_offset);
    IO_WAIT;

    // PIC ICW 3
    outb(PIC_MST_CMD + 1, 0x04);
    IO_WAIT;

    outb(PIC_SLV_CMD + 1, 0x02);
    IO_WAIT;

    // PIC ICW 4
    outb(PIC_MST_CMD + 1, 0x01);
    IO_WAIT;

    outb(PIC_SLV_CMD + 1, 0x01);
    IO_WAIT;

    // Masking (Disable all IRQ)
    outb(PIC_MST_CMD + 1, 0xFF);
    IO_WAIT;
    outb(PIC_SLV_CMD + 1, 0xFF);
}

void pic_eoi(uint8_t irq) {
    int i = irq - 0x20;
    uint8_t pic_isr = 0;
    
    switch (i) {
        case 7:
            pic_isr = pic_isr_get() & 0xFF;
            if (pic_isr & 0x80) outb(PIC_MST_CMD, 0x20);
            break;
        case 15:
            pic_isr = (pic_isr_get() >> 8) & 0xFF;
            if (pic_isr & 0x80) outb(PIC_SLV_CMD, 0x20);
            outb(PIC_MST_CMD, 0x20);
            break;
        default:
            if (i >= 8) outb(PIC_SLV_CMD, 0x20);
            outb(PIC_MST_CMD, 0x20);
            break;
    }
}