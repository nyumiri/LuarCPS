/*
 * CPS Kernel - Kernel Object System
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

#include <cps/kobj.h>

extern KObjEntry *const _kobj_begin[];
extern KObjEntry *const _kobj_end[];

void cps_kern_obj_init(void) {
    KObjEntry *entry = NULL;
    for (KObjEntry *const *i = _kobj_begin; i < _kobj_end; i++) {
        entry = *i;
        
        if (entry && entry->klazz && entry->klazz->init) {
            entry->klazz->init(entry);
        }
    }
}