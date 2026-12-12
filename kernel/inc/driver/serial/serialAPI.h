/*
 * CPS Kernel - Serial Driver (Placeholder)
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

#ifndef CPS_SERIAL_API_H
#define CPS_SERIAL_API_H

#include <cps/kobj.h>
#include <cps/ops/io.h>

typedef struct serial_kobj_t SerialKObj;

struct serial_kobj_t {
    KObjEntry base;
    IWritable *writable;
};

#endif // CPS_SERIAL_API_H