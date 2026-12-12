/*
 * CPS Kernel - Kernel Main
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

#include <kernel/early.h>
#include <cps/print.h>
#include <cps/kobj.h>

#include <arch/init.h>
#include <kernel/mbt.h>

extern uint8_t _kern_start[];
extern uint8_t _kern_end[];

void cps_kern_main(uint32_t mbt_const, const void *mbt_info) {    
    cps_arch_init();
    cps_kern_obj_init();

    kprintf("[0.00000] Multiboot Magic: 0x%x\n", mbt_const);
    kprintf("[1.00000] Multiboot Info Addr: %p\n", mbt_info);

    const MultibootInfo *mbt_table = cps_multiboot_extract(mbt_const, mbt_info);
    
    size_t i = 0;
    size_t result = 0;
    CPSMemoryEntry memmap;

    kprintf("------------------------------------------\n");
    while (!(cps_multiboot_memmap_iter(mbt_table, &memmap, &i, &result) < 0)) {
        if (result) {
            kprintf("Memory Type: 0x%x\n", memmap.type);
            kprintf("Memory Addr: 0x%x\n", memmap.addr);
            kprintf("Memory Size: 0x%x\n", memmap.size);
            kprintf("------------------------------------------\n");
        }
    }

    if (cps_kern_early(mbt_const, mbt_info) < 0) {
        // TODO: Panic
        for(;;) __asm__ volatile("hlt");
    };

    int version = 45;

    kprintf("[2.00000] Early Initialization Complete!\n");
    kprintf("[3.00000] System Version: %d\n", version);
    kprintf("[4.00000] System Version Addr: %p\n", &version);
    kprintf("[5.00000] Null Pointer: %p\n", NULL);
    kprintf("[6.00000] Hex Thing: %x\n", 0xFF24);

    int crash = (int) (*(int*)(NULL));
}