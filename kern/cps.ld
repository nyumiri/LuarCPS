/*
 * CPS Kernel - Base Linker Layout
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

INCLUDE const.ld
ENTRY(boot)

SECTIONS
{
    . = 2M;
    . += _kern_offset;

    . = ALIGN(0x1000);
    _kern_start = .;
}

INCLUDE boot.ld
INCLUDE arch.ld

SECTIONS
{
    . = ALIGN(0x1000);
    _kern_end = .;
}