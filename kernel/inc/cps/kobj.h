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

#ifndef CPS_KOBJ_H
#define CPS_KOBJ_H

#include <cps/types.h>

typedef struct kobj_entry_t KObjEntry;
typedef struct kobj_klazz_t KObjKlazz;

struct kobj_klazz_t {
    char id[16];
    void (*init)(KObjEntry *self);
};

struct kobj_entry_t {
    KObjKlazz *klazz;
    const void *const stc_data;
};

#define cps_container_of(MPTR, T, M) ({         \
    const typeof(((T*)0)->M) *__mptr = (MPTR);  \
    (T*)((char*)(__mptr) - offsetof(T, M));     \
})

#define CPS_KOBJ(T) __attribute__((section(".kobj_entry." #T), used))

void cps_kern_obj_init(void);

#endif // CPS_KOBJ_H