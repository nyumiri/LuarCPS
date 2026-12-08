/*
 * CPS Kernel - x86 Family I/O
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

#ifndef CPS_IO_H
#define CPS_IO_H

#include <cps/types.h>

extern uint8_t inb(uint16_t port);
extern uint16_t inw(uint16_t port);

extern void outb(uint16_t port, uint8_t value);
extern void outw(uint16_t port, uint16_t value);

#endif // CPS_IO_H