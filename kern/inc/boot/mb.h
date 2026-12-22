/*
 * CPS Kernel - Multiboot V1 Boot Info Header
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

#ifndef CPS_MULTIBOOT1_H
#define CPS_MULTIBOOT1_H

#include <kern/btinfo.h>

#define MULTIBOOT1_HANDSHAKE 0x2BADB002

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

    uint32_t drives_len;
    uint32_t drives_addr;

    uint32_t conf_table;

    uint32_t btloader_name;
} __attribute__((packed));

typedef struct multiboot_info MbootInfo;

struct multiboot_memmap {
    uint32_t size;
    uint64_t addr;
    uint64_t len;
    uint32_t type;
} __attribute__((packed));

typedef struct multiboot_memmap MBootMemmap;

void cps_multiboot1_extract(const void *mb_info, CPSBootInfo *info);

#endif // CPS_MULTIBOOT1_H