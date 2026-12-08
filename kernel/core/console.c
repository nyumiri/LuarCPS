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

#include <kernel/console.h>
#include <kernel/mem.h>
#include <kernel/str.h>

#define CRING_MAX 16384

typedef struct cps_console_ring CPSConsoleRing;

struct cps_console_ring {
    char buf[CRING_MAX];
    size_t rpos, wpos;
    size_t count;
};

static CPSConsoleRing console_ring = {0};
static CPSConsole *entries = NULL;

void cps_console_register(CPSConsole *entry) {
    if (!entry) return;
    
    if (!entries) {
        entries = entry;
        return;
    }

    CPSConsole* node = entries;
    while (node->next) node = node->next;
    node->next = entry;
}

void cps_console_flush(void) {
    if (!entries) return;
    if (!console_ring.count) return;

    size_t size = CRING_MAX;
    size_t to_read = console_ring.count;

    size_t end = console_ring.rpos + to_read;
    IWritable **op = NULL;
    if (end > size) {
        size_t first = size - console_ring.rpos;
        size_t second = to_read - first;

        for (CPSConsole* node = entries; node != NULL; node = node->next) {
            op = node->writable;
            if (!op || !(*op)->write) continue;
            if (first > 0) (*op)->write(op, console_ring.buf + console_ring.rpos, first);
            if (second > 0) (*op)->write(op, console_ring.buf, second);
        }
        
        console_ring.rpos = end % size;
        goto r_end;
    }

    for (CPSConsole* node = entries; node != NULL; node = node->next) {
        op = node->writable;
        if (!op || !(*op)->write) continue;
        (*op)->write(op, console_ring.buf + console_ring.rpos, to_read);
    }
    console_ring.rpos = (end == size) ? 0 : end;
r_end:
    console_ring.count -= to_read;
}

SSIZE cps_console_write(const char *buf, size_t len) {
    if (!buf) return -1;

    size_t size = CRING_MAX;
    size_t occuped = console_ring.count;
    size_t avail = size - occuped;

    if (!avail) return 0;
    size_t strLen = strlen(buf);
    
    size_t real_len = strLen < len ? strLen : len;
    size_t to_write = (real_len <= avail) ? real_len : avail;

    size_t end = console_ring.wpos + to_write;
    
    if (end > size) {
        size_t first = size - console_ring.wpos;
        size_t second = to_write - first;
        size_t newpos = end % size;

        memcpy(console_ring.buf + console_ring.wpos, buf, first);
        memcpy(console_ring.buf, buf + first, second);

        console_ring.wpos = newpos;
        goto w_end;
    }

    memcpy(console_ring.buf + console_ring.wpos, buf, to_write);
    console_ring.wpos = (end == size) ? 0 : end;
w_end:
    console_ring.count += to_write;
    return to_write;
}