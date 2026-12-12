/*
 * CPS Kernel - I/O Interfaces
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

#ifndef CPS_IO_OPS_H
#define CPS_IO_OPS_H

#include <cps/types.h>

typedef struct writable_op_t IWritable;
typedef struct readable_op_t IReadable;

struct writable_op_t {
    SSIZE (*write)(IWritable **self, const void *buf, size_t count);
};

struct readable_op_t {
    SSIZE (*read)(IReadable **self, void *buf, size_t count);
};

#endif // CPS_IO_OPS_H