/*
 * CPS Kernel - Multiboot V1 Boot Info Parser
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

#define PTV(addr)           (0xC0000000 + (uintptr_t)(addr))
#define MULTIBOOT_MEM       (1 << 6)
#define MULTIBOOT_BTLOADER  (1 << 9)

#define MEM_SIZE_LIMIT      0x100000000ULL
#define MEM_ADDR_LIMIT      (MEM_SIZE_LIMIT - 1)

#include <boot/mb.h>

static int cps_multiboot1_mmap_next(const CPSBootInfo *info, CPSMemmapIter *iter) {
    if ((!info || !info->memmap_addr) || !iter) return -1;

    size_t pos = iter->index;
    iter->valid = 0;

    if (pos >= info->memmap_len) return -1;

    const MBootMemmap *map_index = (const MBootMemmap *) (info->memmap_addr + pos);
    
    if (map_index->addr > MEM_ADDR_LIMIT) goto m_end;

    uint64_t end = map_index->addr + map_index->len;
    if (end > MEM_SIZE_LIMIT || end < map_index->addr) end = MEM_SIZE_LIMIT;

    uint32_t len = (uint32_t) (end - map_index->addr);
    if (!len) goto m_end;

    CPSMemmapEntry *out = &iter->entry;

    out->type = map_index->type;
    out->addr = (uintptr_t) map_index->addr;
    out->len = len;
    
    iter->valid = 1;
m_end:
    iter->index += map_index->size + sizeof(map_index->size);
    return 0;
}

void cps_multiboot1_extract(const void *mb_info, CPSBootInfo *info) {
    if (!mb_info || !info) return;
    const MbootInfo *mb = (const MbootInfo *) PTV(mb_info);
    
    if ((mb->flags & MULTIBOOT_BTLOADER) != 0)
        info->btloader_name = (const char *) PTV(mb->btloader_name);
    else
        info->btloader_name = "Unknown";
    
    info->mem_l = mb->mem_l;
    info->mem_u = mb->mem_u;
    
    if ((mb->flags & MULTIBOOT_MEM) != 0) {
        info->memmap_addr = PTV(mb->memmap_ptr);
        info->memmap_len = mb->memmap_len;
        info->mmap_next = cps_multiboot1_mmap_next;
    }
}