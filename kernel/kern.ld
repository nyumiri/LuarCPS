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

KERN_OFFSET = 0xC0000000;

SECTIONS
{
    . = 2M;
    
    . += KERN_OFFSET;

    . = ALIGN(4K);
    _kern_start = .;
    
    .multiboot : AT(ADDR(.multiboot) - KERN_OFFSET)
    {
        . = ALIGN(8);
        KEEP(*(.multiboot));
    }

    . = ALIGN(4K);
    .text : AT(ADDR(.text) - KERN_OFFSET)
    {
        *(.text .text*);
    }

    . = ALIGN(4K);
    .rodata : AT(ADDR(.rodata) - KERN_OFFSET)
    {
        *(.rodata .rodata*);
        . - ALIGN(4);
        _kobj_begin = .;
        KEEP(*(.kobj_entry*))
        _kobj_end = .;
    }

    . = ALIGN(4K);
    .data : AT(ADDR(.data) - KERN_OFFSET)
    {
        *(.data .data*);
    }
    
    . = ALIGN(4K);
    .bss : AT(ADDR(.bss) - KERN_OFFSET)
    {
        _bss_begin = .;
        *(COMMON)
        *(.bss .bss*);
        _bss_end = .;

        . = ALIGN(4K);
        KEEP(*(.kern_pag));
        . = ALIGN(4K);
    }

    . = ALIGN(4K);
    _kern_end = .;
}