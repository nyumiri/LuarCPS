/*
 * CPS Kernel - Linker Boot Protocol Headers - i386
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

SECTIONS
{
    .multiboot : AT(ADDR(.multiboot) - _kern_offset)
    {
        . = ALIGN(8);
        KEEP(*(.multiboot));
    }
}