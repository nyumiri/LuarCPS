; ----------------------------------------------------------
; CPS Kernel - x86 Family Global Descriptor Load - i386
; 
; Copyright (c) 2026, LuarCPS Contributors.
; All rights reserved.
; 
; SPDX-License-Identifier: BSD-2-Clause
;  
; This Software is Licensed by BSD 2-Clause License.
; See Details on LICENSE file localized in Repository Root.
; ----------------------------------------------------------

section .text
global cps_gdt_load

cps_gdt_load:
    mov         eax, [esp + 4]
    lgdt        [eax]
    jmp         0x08:_reload_segs

_reload_segs:
    mov         ax, 0x10
    mov         ds, ax
    mov         es, ax
    mov         fs, ax
    mov         gs, ax
    mov         ss, ax
    ret