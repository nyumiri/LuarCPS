/*
 * CPS Kernel - I/O Interface - x86 Family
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

#ifndef CPS_IO_H
#define CPS_IO_H

#include <cps/types.h>

void cps_outb(uint16_t addr, uint8_t data);
void cps_outw(uint16_t addr, uint16_t data);

uint8_t cps_inb(uint16_t addr);
uint16_t cps_inw(uint16_t addr);

#endif // CPS_IO_H