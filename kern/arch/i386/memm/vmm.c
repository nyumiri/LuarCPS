/*
 * CPS Kernel - Virtual Memory Mapper - i386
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

#include <cps/types.h>
#include <cps/mem.h>

#include <arch/memm.h>

extern uint32_t _kern_start[];
extern uint32_t _kern_roend[];

/* Macros */

#define PG_4KB_SIZE             (1ULL << 12)
#define PG_4KB_SHIFT            (PG_4KB_SIZE - 1)
#define PG_ALIGN_UPPER(x)       (((x) + PG_4KB_SHIFT) & ~PG_4KB_SHIFT)
#define PG_ALIGN_DOWN(x)        ((x) & ~PG_4KB_SHIFT)

#define PAGE_ATTR_P             (1 << 0)
#define PAGE_ATTR_WT            (1 << 1)

#define AS_PHY(x)               (((uintptr_t) (x)) - 0xC0000000)

/* VMM Internal Data */

uint32_t *page_dir              = (uint32_t *) 0xFFFFF000;
uint32_t (*page_tables)[1024]   = (uint32_t (*)[1024]) 0xFFC00000;

/* Internal Functions */

void invl_pg(void *i) {
    __asm__ volatile(
        "invlpg (%0)"
        :
        : "r"(i)
        : "memory"
    );
}

/* Public Functions */

int cps_vmm_init(void *kern_s_end) {
    if (!kern_s_end) return -1;
    uintptr_t raw_kern_end = (uintptr_t) kern_s_end;

    uintptr_t akern_start  = (uintptr_t) PG_ALIGN_DOWN((uintptr_t) &_kern_start);
    uintptr_t akern_roend  = (uintptr_t) PG_ALIGN_UPPER((uintptr_t) &_kern_roend);
    uintptr_t akern_end    = (uintptr_t) PG_ALIGN_UPPER(raw_kern_end);

    size_t pages = (akern_roend - akern_start) >> 12;

    uint32_t kern_pte = cps_pmm_alloc();
    if (!kern_pte) return -2;

    size_t temp_i = 769;
    
    page_dir[temp_i] = (kern_pte & ~0xFFF) | PAGE_ATTR_P | PAGE_ATTR_WT;
    invl_pg(&page_tables[temp_i][0]);

    memset(&page_tables[temp_i][0], 0, 0x1000);
    
    for (size_t i = 0; i < pages; i++) {
        uintptr_t virt = akern_start + (i * 0x1000);
        uintptr_t phys = AS_PHY(virt);

        page_tables[temp_i][((virt >> 12) & 0x3FF)] = phys | PAGE_ATTR_P;
    }

    pages = (akern_end - akern_roend) >> 12;

    for (size_t i = 0; i < pages; i++) {
        uintptr_t virt = akern_roend + (i * 0x1000);
        uintptr_t phys = AS_PHY(virt);

        page_tables[temp_i][((virt >> 12) & 0x3FF)] = phys | PAGE_ATTR_P | PAGE_ATTR_WT;
    }

    page_dir[768] = kern_pte | PAGE_ATTR_P | PAGE_ATTR_WT;
    page_dir[temp_i] = 0;

    __asm__ volatile(
        "mov %%cr3, %%eax\n\t"
        "mov %%eax, %%cr3\n\t"
        :
        :
        : "eax", "memory"
    );

    return 0;
}

int cps_vmm_map(uintptr_t virt, uintptr_t phy, uint16_t flags) {
    size_t pd_i = (virt >> 22);
    size_t pt_i = (virt >> 12) & 0x3FF;

    if ((page_dir[pd_i] & PAGE_ATTR_P)) {
        page_tables[pd_i][pt_i] = (phy & ~0xFFF) | flags;
        
        invl_pg((void*) virt);
        return 0;
    }

    uint32_t page = (uint32_t) cps_pmm_alloc();
    if (!page) return -1;

    page_dir[pd_i] = (page & ~0xFFF) | PAGE_ATTR_P | PAGE_ATTR_WT;
    
    invl_pg(&page_tables[pd_i][0]);

    memset(&page_tables[pd_i][0], 0, 0x1000);
    page_tables[pd_i][pt_i] = (phy & ~0xFFF) | flags;

    invl_pg((void*) virt);
    return 0;
};

int cps_vmm_unmap(uintptr_t virt) {
    size_t pd_i = (virt >> 22);
    size_t pt_i = (virt >> 12) & 0x3FF;

    if ((page_dir[pd_i] & PAGE_ATTR_P) == 0) return -1;

    page_tables[pd_i][pt_i] = 0;
    invl_pg((void*) virt);
    return 0;
}