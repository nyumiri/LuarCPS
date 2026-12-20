/*
 * CPS Kernel - Early Serial Interface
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

#ifndef CPS_SERIAL_H
#define CPS_SERIAL_H

#include <cps/types.h>

int cps_early_serial_init(void);
SSIZE cps_early_serial_write(const uint8_t *buf, size_t len);

SSIZE cps_early_serial_putc(char c);
SSIZE cps_early_serial_puts(const char *str);

#endif // CPS_SERIAL_H