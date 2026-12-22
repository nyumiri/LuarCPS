/*
 * CPS Kernel - Boot Information Header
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

#ifndef CPS_BOOT_INFO_H
#define CPS_BOOT_INFO_H

#include <cps/types.h>

typedef struct cps_boot_info CPSBootInfo;

typedef struct cps_mmap_entry CPSMemmapEntry;
typedef struct cps_mmap_iter CPSMemmapIter;

struct cps_boot_info {
    uintptr_t memmap_addr;
    size_t memmap_len;

    int (*mmap_next)(CPSMemmapIter *iter);
};

struct cps_mmap_entry {
    size_t type;
    uintptr_t addr;
    size_t len;
};

struct cps_mmap_iter {
    int valid;
    size_t index;
    CPSMemmapEntry entry;
};

#endif // CPS_BOOT_INFO_H