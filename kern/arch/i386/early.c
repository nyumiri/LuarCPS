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
    if (cps_early_pmm_init(&info) == NULL) {
        kprintf("[0.15000] CPS: Panic! PMM cannot be initialized, System Halting...\n");
        for (;;) cps_cpu_halt();
    }
    
    kprintf("[1.00000] CPS: Early Boot Complete\n");
    cps_kern_main(&info);
};