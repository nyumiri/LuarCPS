/*
 * CPS Kernel - Linker Kernel Layout - i386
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
    . = ALIGN(0x1000);
    .text : AT(ADDR(.text) - _kern_offset)
    {
        *(.text .text*);
    }

    . = ALIGN(0x1000);
    .rodata : AT(ADDR(.rodata) - _kern_offset)
    {
        *(.rodata .rodata*);
    }

    . = ALIGN(0x1000);
    _kern_roend = .;

    . = ALIGN(0x1000);
    .data : AT(ADDR(.data) - _kern_offset)
    {
        *(.data .data*);
    }
    
    . = ALIGN(0x1000);
    .bss (NOLOAD) : AT(ADDR(.bss) - _kern_offset)
    {
        . = ALIGN(0x10);
        KEEP(*(.bss.stack))

        . = ALIGN(0x04);
        _bss_start = .;
        
        *(COMMON);
        *(.bss .bss*);

        . = ALIGN(0x04);
        _bss_end = .;

        . = ALIGN(0x1000);
        KEEP(*(.pagedir));
        . = ALIGN(0x1000);
    }
}