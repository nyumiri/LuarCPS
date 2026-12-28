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
    size_t current_index;
    size_t free_frames;
};

static PhyMemManager phymm = {0};

/* Internal Functions */

inline static void pmm_bitmap_set(uint32_t *bt, size_t i) {
    bt[i >> 5] |= (1U << (i & BMAP_SHIFT));
}

inline static void pmm_bitmap_clear(uint32_t *bt, size_t i) {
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
    phymm.current_index = phymm.length;
    phymm.free_frames = 0;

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

        for (size_t i = page_init; i < page_end; i++) {
            pmm_bitmap_clear(phymm.bitmap, i);
            phymm.free_frames++;
        }
        
        size_t fist_i = page_init >> 5;
        if (fist_i < phymm.current_index)
            phymm.current_index = fist_i;
    }

    uintptr_t safe_end_addr = PG_ALIGN_UPPER((uintptr_t)phymm.bitmap + (phymm.length * sizeof(uint32_t)));
    
    kprintf("* Kernel End Address: %p\n", (void *) _kern_end);
    kprintf("* Safe Kernel Static End: %p\n", (void *) safe_end_addr);
    kprintf("* Physical Memory Map: %p\n", (void *) phymm.bitmap);
    kprintf("* Bitmap Length: 0x%x\n", phymm.length);
    kprintf("* Bitmap Size (bytes): 0x%x\n", phymm.length * sizeof(uint32_t));
    kprintf("* Bitmap Free Index: 0x%x\n", phymm.current_index);

    kprintf("* Available Memory: %d MB\n", phymm.free_frames >> 8);

    return (void *) safe_end_addr;
}

uintptr_t cps_pmm_alloc(void) {
    if (!phymm.free_frames) return 0;

    if (phymm.bitmap[phymm.current_index] != 0xFFFFFFFF) {
        size_t bit_pos = __builtin_ctz(~phymm.bitmap[phymm.current_index]);
        size_t page = (phymm.current_index << 5) + bit_pos;
        
        pmm_bitmap_set(phymm.bitmap, page);
        phymm.free_frames--;
        return (uintptr_t) page << 12;
    }

    uintptr_t addr = 0;
    for (size_t i = 0; i < phymm.length; i++) {
        if (phymm.bitmap[i] == 0xFFFFFFFF) continue;

        size_t bit_pos = __builtin_ctz(~phymm.bitmap[i]);
        size_t page = (i << 5) + bit_pos;
        
        pmm_bitmap_set(phymm.bitmap, page);
        phymm.free_frames--;
        phymm.current_index = i;
        
        addr = page << 12;
        break;
    }

    return addr;
}

int cps_pmm_free(uintptr_t addr) {
    if ((addr & 0xFFF) != 0) return -1;

    size_t page = addr >> 12;
    if (!page) return -1;

    size_t index = page >> 5;
    size_t bit = (1U << (page & BMAP_SHIFT));

    if ((phymm.bitmap[index] & bit) == 0) return -2;

    pmm_bitmap_clear(phymm.bitmap, page);
    phymm.free_frames++;

    if (phymm.current_index > index)
        phymm.current_index = index;
    
    return 0;
}

uintptr_t cps_pmm_alloc_ex(size_t count) {
    size_t free_pages = 0;
    size_t start_page = 0;
    size_t end_page = 0;

    int founded = 0;

    uintptr_t addr = 0;

    for (size_t i = phymm.current_index; i < phymm.length; i++) {
        if (founded) break;

        if (phymm.bitmap[i] == 0xFFFFFFFF) {         
            free_pages = 0;
            start_page = 0;
            continue;
        }

        for (size_t j = 0; j < BMAP_SIZE; j++) {
            uint32_t bit = 1U << j;

            if ((phymm.bitmap[i] & bit) == 0) {
                if (!free_pages)
                    start_page = (i << 5) + j;
                
                free_pages++;
                
                if (free_pages < count) continue;
                
                end_page = (i << 5) + j;

                addr = start_page << 12;
                founded = 1;
                break;
            } else {
                start_page = 0;
                free_pages = 0;
            }
        }
    }

    if (!founded) return -1;
    
    for (size_t i = start_page; i <= end_page; i++)
        pmm_bitmap_set(phymm.bitmap, i);

    for (size_t i = phymm.current_index; i < phymm.length; i++) {
        if (phymm.bitmap[i] != 0xFFFFFFFF) break;

        phymm.current_index++;
    }
    
    phymm.free_frames -= count;
    return addr;
}

int cps_pmm_free_ex(uintptr_t addr, size_t count) {
    if ((addr & 0xFFF) != 0) return -1;

    size_t start_page = addr >> 12;
    if (!start_page) return -2;

    int stop = 0;
    size_t used_pages = 0;
    size_t end_page = 0;

    size_t start_index = start_page >> 5;
    size_t start_bit = start_page & BMAP_SHIFT;

    for (size_t i = start_index; i < phymm.length; i++) {
        if (stop) break;

        size_t bpos = (i == start_index ? start_bit : 0);

        for (size_t j = bpos; j < BMAP_SIZE; j++) {
            uint32_t bit = (1U << j);

            if ((phymm.bitmap[i] & bit)) {
                used_pages++;

                if (used_pages < count) continue;

                end_page = (i << 5) + j;
                stop = 1;
                break;
            } else {
                used_pages = 0;
                stop = 1;
                break;
            }
        }
    }

    if (!used_pages) return -2;
    
    for (size_t i = start_page; i <= end_page; i++)
        pmm_bitmap_clear(phymm.bitmap, i);
    
    phymm.free_frames += count;
    
    if (phymm.current_index > start_index)
        phymm.current_index = start_index;
    
    return 0;
}