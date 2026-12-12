/*
 * CPS Kernel - x86 Multiboot Parser - i386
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

#include <kernel/mbt.h>
#include <kernel/mem.h>

#define MULTIBOOT_HANDSHAKE 0x2BADB002
#define MULTIBOOT_MEM       (1 << 6)

#define MEM_ADDR_LIMIT 0xFFFFFFFFULL
#define MEM_SIZE_LIMIT 0x100000000ULL

struct multiboot_info {
    uint32_t flags;

    uint32_t mem_l;
    uint32_t mem_u;

    uint32_t boot_dev;
    uint32_t cmd;

    uint32_t modules_count;
    uint32_t modules_ptr;

    uint32_t symbol_table[4];

    uint32_t memmap_len;
    uint32_t memmap_ptr;
} __attribute__((packed));

struct multiboot_memmap {
    uint32_t size;
    uint64_t addr;
    uint64_t len;
    uint32_t type;
} __attribute__((packed));

typedef struct multiboot_memmap MultibootMemoryMap;

static MultibootInfo multiboot_table = {0};

const MultibootInfo *cps_multiboot_extract(uint32_t mbt_const, const void *mbt_info) {
    if (mbt_const != MULTIBOOT_HANDSHAKE) return NULL;
    
    memcpy(&multiboot_table, mbt_info, sizeof(MultibootInfo));
    return &multiboot_table;
}

int cps_multiboot_memmap_iter(const MultibootInfo *info, CPSMemoryEntry *out, size_t *i, size_t *result) {
    if (!info || !out || !i || !result) return -1;
    if ((info->flags & MULTIBOOT_MEM) == 0) return -1;

    size_t pos = *i;
    *result = 0;

    if (pos >= info->memmap_len) return -1;

    const MultibootMemoryMap *map_index = (const MultibootMemoryMap *) ((info->memmap_ptr + 0xC0000000) + pos);
    
    if (map_index->addr > MEM_ADDR_LIMIT) goto m_end;

    uint64_t end = map_index->addr + map_index->len;
    if (end > MEM_SIZE_LIMIT || end < map_index->addr) end = MEM_SIZE_LIMIT;

    uint32_t len = (uint32_t) (end - map_index->addr);
    if (!len) goto m_end;

    out->type = map_index->type;
    out->addr = (uint32_t) map_index->addr;
    out->size = len;
    *result = 1;
m_end:
    *i += map_index->size + sizeof(map_index->size);
    return 0;
}