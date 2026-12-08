; ----------------------------------------------------------
; CPS Kernel - x86 Family Interrupt Descriptor Load - i386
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
global cps_idt_load

cps_idt_load:
    mov         eax, [esp + 4]
    lidt        [eax]
    ret