/*
 * CPS Kernel - Console Module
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

#ifndef CPS_CONSOLE_H
#define CPS_CONSOLE_H

#include <cps/ops/io.h>

typedef struct cps_console_t CPSConsole;

struct cps_console_t {
    char name[16];
    IWritable** writable;
    CPSConsole *next;
};

void cps_console_register(CPSConsole *entry);
void cps_console_flush(void);

SSIZE cps_console_write(const char *buf, size_t len);

#endif // CPS_CONSOLE_H