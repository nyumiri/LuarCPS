/*
 * CPS Kernel - Boot Information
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

#include <cps/print.h>
#include <cps/mem.h>

void cps_boot_info_dump(const CPSBootInfo *info) {
    if (!info) return;

    kprintf("* Bootloader ID: %s\n", info->btloader_name);
    kprintf("* Memory Lower: 0x%x\n", info->mem_l);
    kprintf("* Memory Upper: 0x%x\n", info->mem_u);
}

const CPSMemmapEntry *cps_memmap_get(const CPSMemmapIter *iter) {
    if (iter && iter->valid) return &iter->entry;
    
    return NULL;
}

void cps_memmap_dump(const CPSMemmapEntry *entry) {
    if (!entry) return;

    kprintf("* Memory Type: 0x%x\n", entry->type);
    kprintf("* Memory Address: 0x%x\n", entry->addr);
    kprintf("* Memory Length: 0x%x\n", entry->len);
}

int cps_memmap_next(const CPSBootInfo *info, CPSMemmapIter *iter) {
    if ((!info || !info->mmap_next) || !iter) return -1;

    return info->mmap_next(info, iter);
}

void cps_memmap_iter_reset(CPSMemmapIter *iter) {
    if (!iter) return;

    memset(iter, 0, sizeof(CPSMemmapIter));
}