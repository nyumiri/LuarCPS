/*
 * CPS Kernel - Early Phase Init - i386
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

#include <kern/btinfo.h>
#include <kern/main.h>
#include <kern/sio.h>
#include <kern/printb.h>

#include <arch/io.h>
#include <arch/memm.h>

#include <boot/mb.h>

#include <cps/hal/cpu.h>
#include <cps/print.h>

/* Legacy PIC */

#define PIC_MST_CMD 0x20
#define PIC_SLV_CMD 0xA0

#define IO_WAIT cps_outb(0x80, 0)

static void early_legacy_pic_remap(uint8_t mst_offset, uint8_t slv_offset) {
    // PIC ICW 1
    cps_outb(PIC_MST_CMD, 0x11);
    IO_WAIT;
    
    cps_outb(PIC_SLV_CMD, 0x11);
    IO_WAIT;

    // PIC ICW 2
    cps_outb(PIC_MST_CMD + 1, mst_offset);
    IO_WAIT;

    cps_outb(PIC_SLV_CMD + 1, slv_offset);
    IO_WAIT;

    // PIC ICW 3
    cps_outb(PIC_MST_CMD + 1, 0x04);
    IO_WAIT;

    cps_outb(PIC_SLV_CMD + 1, 0x02);
    IO_WAIT;

    // PIC ICW 4
    cps_outb(PIC_MST_CMD + 1, 0x01);
    IO_WAIT;

    cps_outb(PIC_SLV_CMD + 1, 0x01);
    IO_WAIT;

    // Masking (Disable all IRQ)
    cps_outb(PIC_MST_CMD + 1, 0xFF);
    IO_WAIT;
    cps_outb(PIC_SLV_CMD + 1, 0xFF);
}

/* General Arch Init */

static CPSBootInfo info = {0};

static int boot_protocol_check(CPSBootInfo *info, uint32_t magic, const void *addr) {
    if ((magic == MULTIBOOT1_HANDSHAKE) && addr) {
        cps_multiboot1_extract(addr, info);
        return 0;
    }

    return -1;
}

void early_init(uint32_t mb_const, const uint32_t mb_addr) {    
    if (cps_early_serial_init() == 0)
        cps_set_kprintf_api(cps_early_serial_putc, cps_early_serial_puts, NULL);

    kprintf("[0.00000] CPS: CPU Init Phase\n");
    cps_cpu_early_init();
    
    /* I Hate You */
    kprintf("[0.05000] CPS: Legacy PIC Remap\n");
    early_legacy_pic_remap(0x20, 0x28);

    kprintf("[0.10000] CPS: Check Boot Protocol\n");
    if (boot_protocol_check(&info, mb_const, (const void *)mb_addr) != 0) {
        kprintf("[0.15000] CPS: Panic! Unknown Boot Procotol, System Halting...\n");
        for (;;) cps_cpu_halt();
    }

    kprintf("[0.20000] CPS: Bootstrapping PMM\n");
    void *real_kern_end = cps_early_pmm_init(&info);
    if (!real_kern_end) {
        kprintf("[0.25000] CPS: Panic! PMM cannot be initialized, System Halting...\n");
        for (;;) cps_cpu_halt();
    }

    kprintf("[0.30000] CPS: Initializing VMM\n");
    if (cps_vmm_init(real_kern_end) < 0) {
        kprintf("[0.35000] CPS: Panic! VMM cannot be initialized, System Halting...\n");
        for (;;) cps_cpu_halt();
    }

    /* Hello World Placeholder */

    cps_vmm_map(0xC00B8000, 0xB8000, 1 | (1 << 1) | (1 << 4));
    
    uint16_t *vga = (uint16_t *) 0xC00B8000;
    vga[0] = (uint16_t) '[' | (uint16_t) (0x70 << 8);
    vga[1] = (uint16_t) '0' | (uint16_t) (0x70 << 8);
    vga[2] = (uint16_t) '.' | (uint16_t) (0x70 << 8);
    vga[3] = (uint16_t) '3' | (uint16_t) (0x70 << 8);
    vga[4] = (uint16_t) '5' | (uint16_t) (0x70 << 8);
    vga[5] = (uint16_t) '0' | (uint16_t) (0x70 << 8);
    vga[6] = (uint16_t) '0' | (uint16_t) (0x70 << 8);
    vga[7] = (uint16_t) '0' | (uint16_t) (0x70 << 8);
    vga[8] = (uint16_t) ']' | (uint16_t) (0x70 << 8);
    vga[9] = (uint16_t) ' ' | (uint16_t) (0x70 << 8);
    vga[10] = (uint16_t) 'C' | (uint16_t) (0x70 << 8);
    vga[11] = (uint16_t) 'P' | (uint16_t) (0x70 << 8);
    vga[12] = (uint16_t) 'S' | (uint16_t) (0x70 << 8);
    vga[13] = (uint16_t) ':' | (uint16_t) (0x70 << 8);
    vga[14] = (uint16_t) ' ' | (uint16_t) (0x70 << 8);
    vga[15] = (uint16_t) 'V' | (uint16_t) (0x70 << 8);
    vga[16] = (uint16_t) 'G' | (uint16_t) (0x70 << 8);
    vga[17] = (uint16_t) 'A' | (uint16_t) (0x70 << 8);
    vga[18] = (uint16_t) ' ' | (uint16_t) (0x70 << 8);
    vga[19] = (uint16_t) 'O' | (uint16_t) (0x70 << 8);
    vga[20] = (uint16_t) 'K' | (uint16_t) (0x70 << 8);
    
    for (size_t i = 0; i < 24; i++)
        vga[21 + i] = (uint16_t) ' ' | (uint16_t) (0x70 << 8);

    cps_vmm_unmap(0xC00B8000);

    kprintf("[1.00000] CPS: Early Boot Complete\n");
    cps_kern_main(&info);
};