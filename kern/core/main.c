/*
 * CPS Kernel - Kernel Main Entrypoint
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

#include <kern/main.h>
#include <cps/print.h>

void cps_kern_main(const CPSBootInfo *info) {
    (void)info;
    kprintf("[1.10000] CPS: Version 0.0.1-a\n");
    
    // kprintf("[1.20000] CPS: Boot Info\n");
    // cps_boot_info_dump(info);

    // kprintf("[1.30000] CPS: Memory Map\n");

    // CPSMemmapIter iter = {0};
    // while (cps_memmap_next(info, &iter) == 0) {
    //     const CPSMemmapEntry *memmap = cps_memmap_get(&iter);
    //     if (memmap) {
    //         cps_memmap_dump(memmap);
    //         kprintf("-----------------------------\n");
    //     }
    // }
}