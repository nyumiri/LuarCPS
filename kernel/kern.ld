/*
 * CPS Kernel - i386 Linker Layout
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

ENTRY(_start)

SECTIONS
{
    . = 2M;
    
    .multiboot : ALIGN(4K)
    {
        . = ALIGN(8);
        KEEP(*(.multiboot));
    }

    .text : ALIGN(4K)
    {
        *(.text .text*);
    }

    .rodata : ALIGN(4K)
    {
        *(.rodata .rodata*);
        . - ALIGN(4);
        _kobj_begin = .;
        KEEP(*(.kobj_entry*))
        _kobj_end = .;
    }

    .data : ALIGN(4K)
    {
        *(.data .data*);
    }
    
    .bss : ALIGN(4K)
    {
        _bss_begin = .;
        *(COMMON)
        *(.bss .bss*);
        _bss_end = .;
    }
}