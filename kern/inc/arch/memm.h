/*
 * CPS Kernel - Memory Management - x86 Family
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

#ifndef CPS_MEMM_H
#define CPS_MEMM_H

#include <kern/btinfo.h>

void *cps_early_pmm_init(CPSBootInfo *info);

uintptr_t cps_pmm_alloc(void);
uintptr_t cps_pmm_alloc_ex(size_t count);

int cps_pmm_free(uintptr_t addr);
int cps_pmm_free_ex(uintptr_t addr, size_t count);

int cps_vmm_init(void *kern_s_end);
int cps_vmm_map(uintptr_t virt, uintptr_t phy, uint16_t flags);
int cps_vmm_unmap(uintptr_t virt);

#endif // CPS_MEMM_H