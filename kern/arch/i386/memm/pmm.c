/*
 * CPS Kernel - Physical Memory Mapper - i386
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

#include <arch/memm.h>
#include <cps/print.h>
#include <cps/mem.h>

extern uint32_t _kern_start[];
extern uint32_t _kern_end[];

/* Macros */

#define PG_4KB_SIZE             (1ULL << 12)
#define PG_4KB_SHIFT            (PG_4KB_SIZE - 1)
#define PG_ALIGN_UPPER(x)       (((x) + PG_4KB_SHIFT) & ~PG_4KB_SHIFT)
#define PG_ALIGN_DOWN(x)        ((x) & ~PG_4KB_SHIFT)

#define BMAP_SIZE               (1 << 5)
#define BMAP_SHIFT              (BMAP_SIZE - 1)
#define BMAP_ALIGN_UPPER(x)     (((x) + BMAP_SHIFT) & ~BMAP_SHIFT)

#define MEM_CAP                 (1ULL << 32)

#define AS_VRT(x)               (((uintptr_t) (x)) + 0xC0000000)
#define AS_PHY(x)               (((uintptr_t) (x)) - 0xC0000000)

/* PMM Internal Data */

typedef struct pmm PhyMemManager;

struct pmm {
    uint32_t *bitmap;
    
    size_t length;
    size_t last_free;
};

static PhyMemManager phymm = {0};

/* Internal Functions */

void pmm_bitmap_set(uint32_t *bt, size_t i) {
    bt[i >> 5] |= (1U << (i & BMAP_SHIFT));
}

void pmm_bitmap_clear(uint32_t *bt, size_t i) {
    bt[i >> 5] &= ~(1U << (i & BMAP_SHIFT));
}

/* Public Functions */

void *cps_early_pmm_init(CPSBootInfo *info) {
    if (!info) return NULL;

    uintptr_t kernel_phy_end = AS_PHY(&_kern_end);

    uint64_t end_addr = 0;
    CPSMemmapIter iter = {0};

    while (cps_memmap_next(info, &iter) == 0) {
        const CPSMemmapEntry *mmap = cps_memmap_get(&iter);
        if (!mmap || mmap->type != 1) continue;

        uint64_t block_start = (uint64_t) mmap->addr;
        uint64_t block_end = block_start + (uint64_t) mmap->len;

        /* 
         * Double Check for 4GB Limit on 32Bit
         * if anything on boot protocol parsing fails
         */

        if (block_end > MEM_CAP)
            block_end = MEM_CAP;

        uint64_t aligned_start = PG_ALIGN_UPPER(block_start);
        uint64_t aligned_end = PG_ALIGN_DOWN(block_end);

        if (aligned_end <= aligned_start) continue;

        if (aligned_end > end_addr)
            end_addr = aligned_end;
    }

    size_t pages_count = (size_t) (end_addr >> 12);
    phymm.length = BMAP_ALIGN_UPPER(pages_count) >> 5;

    cps_memmap_iter_reset(&iter);

    while (cps_memmap_next(info, &iter) == 0) {
        const CPSMemmapEntry *mmap = cps_memmap_get(&iter);
        if (!mmap || mmap->type != 1) continue;

        uint64_t block_start = (uint64_t) mmap->addr;
        uint64_t block_end = block_start + (uint64_t) mmap->len;

        if (block_start < (uint64_t) kernel_phy_end)
            block_start = (uint64_t) kernel_phy_end;

        if (block_end > MEM_CAP)
            block_end = MEM_CAP;

        uint64_t aligned_start = PG_ALIGN_UPPER(block_start);
        uint64_t aligned_end = PG_ALIGN_DOWN(block_end);

        if (aligned_end <= aligned_start) continue;

        size_t pmm_size = phymm.length * sizeof(uint32_t);
        size_t block_size = aligned_end - aligned_start;

        if (block_size < pmm_size) continue;
        
        phymm.bitmap = (uint32_t *) AS_VRT(aligned_start);
        break;
    }

    if (!phymm.bitmap) return NULL;

    memset(phymm.bitmap, 0xFF, phymm.length * sizeof(uint32_t));
    phymm.last_free = phymm.length;

    cps_memmap_iter_reset(&iter);

    while (cps_memmap_next(info, &iter) == 0) {
        const CPSMemmapEntry *mmap = cps_memmap_get(&iter);
        if (!mmap || mmap->type != 1) continue;

        uint64_t block_start = (uint64_t) mmap->addr;
        uint64_t block_end = block_start + (uint64_t) mmap->len;

        if (block_end > MEM_CAP)
            block_end = MEM_CAP;

        uint64_t aligned_start = PG_ALIGN_UPPER(block_start);
        uint64_t aligned_end = PG_ALIGN_DOWN(block_end);

        if (aligned_end <= aligned_start) continue;

        size_t page_init = aligned_start >> 12;
        size_t page_end = aligned_end >> 12;

        uintptr_t bitmap_phy = AS_PHY(phymm.bitmap);
        
        size_t sec_end_pg = PG_ALIGN_UPPER(bitmap_phy + (phymm.length * sizeof(uint32_t))) >> 12;
        if (page_init < sec_end_pg)
            page_init = sec_end_pg;

        if (page_end <= page_init) continue;

        for (size_t i = page_init; i < page_end; i++)
            pmm_bitmap_clear(phymm.bitmap, i);
        
        size_t fist_i = page_init >> 5;
        if (fist_i < phymm.last_free)
            phymm.last_free = fist_i;
    }

    uintptr_t safe_end_addr = PG_ALIGN_UPPER((uintptr_t)phymm.bitmap + (phymm.length * sizeof(uint32_t)));
    
    kprintf("* Kernel End Address: %p\n", (void *) _kern_end);
    kprintf("* Safe Kernel Static End: %p\n", (void *) safe_end_addr);
    kprintf("* Physical Memory Map: %p\n", (void *) phymm.bitmap);
    kprintf("* Bitmap Length: 0x%x\n", phymm.length);
    kprintf("* Bitmap Size (bytes): 0x%x\n", phymm.length * sizeof(uint32_t));
    kprintf("* Bitmap Free Index: 0x%x\n", phymm.last_free);

    return (void *) safe_end_addr;
}