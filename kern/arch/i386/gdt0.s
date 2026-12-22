; ----------------------------------------------------------
; CPS Kernel - GDT Loader Routine - i386
; 
; Copyright (c) 2026, CPS Kernel Contributors.
; All rights reserved.
; 
; SPDX-License-Identifier: BSD-2-Clause
; 
; This software is licensed under the BSD 2-Clause License.
; See the LICENSE file in the root directory for details.
; ----------------------------------------------------------

section .text
global load_gdt

load_gdt:
    mov         eax, [esp + 4]
    
    lgdt        [eax]
    mov         ax, 0x10
    mov         ds, ax
    mov         es, ax
    mov         fs, ax
    mov         gs, ax
    mov         ss, ax
    jmp         0x08:_flush

_flush:
    ret