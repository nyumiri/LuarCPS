; ----------------------------------------------------------
; CPS Kernel - Boot Routine - i386
; 
; Copyright (c) 2026, CPS Kernel Contributors.
; All rights reserved.
; 
; SPDX-License-Identifier: BSD-2-Clause
; 
; This software is licensed under the BSD 2-Clause License.
; See the LICENSE file in the root directory for details.
; ----------------------------------------------------------

PAGE_4M_LEN     equ (1 << 22)
PAGE_4M_SHIFT   equ (PAGE_4M_LEN - 1)

PAGE_4K_LEN     equ (1 << 12)
PAGE_4K_SHIFT   equ (PAGE_4K_LEN - 1)

PAGE_ATTR_P     equ (1 << 0)
PAGE_ATTR_WT    equ (1 << 1)
PAGE_ATTR_4M    equ (1 << 7)

CR0_PG          equ (1 << 31)
CR4_PSE         equ (1 << 4)

; /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
section .text

global boot
extern _kern_start

extern early_init

boot:
    ; Pagedir Array Pointer
    mov         edi, pagedir_start
    sub         edi, 0xC0000000

    ; Setup Pages (Kernel Identity & Higher-half)
    mov         esi, _kern_start                                ; uintptr_t addr = (uintptr_t) &_kern_start - 0xC0000000
    sub         esi, 0xC0000000                                 ;  
    and         esi, (~PAGE_4M_SHIFT) & 0xFFFFFFFF              ; addr = addr & ~PAGE_4M_SHIFT
    or          esi, PAGE_ATTR_P | PAGE_ATTR_WT | PAGE_ATTR_4M  ; addr |= PAGE_ATTR_P | PAGE_ATTR_WT | PAGE_ATTR_4M

    mov dword   [edi], esi                                      ; 0x00000000 (pde[0])       -> addr
    mov dword   [edi + 768 * 4], esi                            ; 0xC0000000 (pde[768 * 4]) -> addr

    ; Setup PG Recursion
    mov         esi, edi
    and         esi, (~PAGE_4K_SHIFT) & 0xFFFFFFFF
    or          esi, PAGE_ATTR_P | PAGE_ATTR_WT

    mov dword   [edi + 1023 * 4], esi
    
    ; Enable Paging
    mov         cr3, edi
    
    mov         esi, cr4
    or          esi, CR4_PSE
    mov         cr4, esi

    mov         esi, cr0
    or          esi, CR0_PG
    mov         cr0, esi

    lea         esi, [start]
    jmp         esi

start:
    ; Invalidate Identity Address (NULL is NULL)
    mov dword   [0xFFFFF000], 0
    invlpg      [0]

    ; Setup Stack and Store Multiboot Info
    lea         esp, [stack_start]
    
    sub         esp, 8
    push dword  ebx
    push dword  eax

    ; Alelua Finally C Code
    call        early_init
    add         esp, 16
lo:
    hlt
    jmp         lo

; /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
section .bss
align 16

stack_end:
    resb        0x2000
stack_start:

; /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
section .pagedir nobits alloc noexec write align=0x1000

pagedir_start:
    resb        PAGE_4K_LEN
pagedir_end: