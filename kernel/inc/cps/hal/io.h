/*
 * CPS Kernel - HAL I/O Layer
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

#ifndef CPS_HAL_IO_H
#define CPS_HAL_IO_H

#include <cps/types.h>

uint8_t cps_inb(uint16_t port);
uint16_t cps_inw(uint16_t port);

void cps_outb(uint16_t port, uint8_t value);
void cps_outw(uint16_t port, uint16_t value);

#endif // CPS_HAL_IO_H