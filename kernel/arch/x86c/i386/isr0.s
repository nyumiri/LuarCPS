; ----------------------------------------------------------
; CPS Kernel - x86 Family ISR Entrypoint - i386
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
extern cps_isr_handler

%macro int_noerr 1
global _isr%1

_isr%1:
    push        0
    push        %1
    jmp         _isr_common
%endmacro

%macro int_err 1
global _isr%1

_isr%1:
    push        %1
    jmp         _isr_common
%endmacro

int_noerr   0
int_noerr   1
int_noerr   2
int_noerr   3
int_noerr   4
int_noerr   5
int_noerr   6
int_noerr   7
int_err     8
int_noerr   9
int_err     10
int_err     11
int_err     12
int_err     13
int_err     14
int_noerr   16
int_err     17
int_noerr   18
int_noerr   19

_isr_common:
    pusha
    mov         ax, 0x10
    mov         ds, ax
    mov         es, ax

    push        esp
    call        cps_isr_handler
    add         esp, 4
    popa
    add         esp, 8
    iret

section .rodata
global _idt_table

_idt_table:
    dd  _isr0
    dd  _isr1
    dd  _isr2
    dd  _isr3
    dd  _isr4
    dd  _isr5
    dd  _isr6
    dd  _isr7
    dd  _isr8
    dd  _isr9
    dd  _isr10
    dd  _isr11
    dd  _isr12
    dd  _isr13
    dd  _isr14
    dd  0x0     ; Reserved (0xF)
    dd  _isr16
    dd  _isr17
    dd  _isr18
    dd  _isr19
