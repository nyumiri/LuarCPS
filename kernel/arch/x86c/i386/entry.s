; ----------------------------------------------------------
; CPS Kernel - x86 Family Entrypoint - i386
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
global _start

extern _bss_begin, _bss_end
extern cps_kern_main

_start:
    ; Store MBT Magic Number
    mov         esi, eax

    ; Clear BSS
    mov         edi, _bss_begin
    mov         ecx, _bss_end
    sub         ecx, edi
    xor         eax, eax
    cld
    rep stosb
    
    ; Init Stack & Call Kernel Main
    lea         esp, [_stack_begin]
    push        ebx
    push        esi
    call        cps_kern_main

_loop:
    hlt
    jmp         _loop

section .bss
align 16

_stack_end:
    resb        16384
_stack_begin: