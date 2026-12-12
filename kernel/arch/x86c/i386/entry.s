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
extern _kern_start, _kern_end
extern cps_kern_main

PAGE_PRESENT    equ  (1 << 0)
PAGE_WRITABLE   equ  (1 << 1)
PAGE_4MB        equ  (1 << 7)

PAGE_SIZE_4M    equ (1 << 22)
PAGE_SIZE_4K    equ (1 << 12)

PAGE_SHIFT_4M   equ PAGE_SIZE_4M - 1
PAGE_SHIFT_4K   equ PAGE_SIZE_4K - 1

_start:
    ; Saving Multiboot Magic Number
    mov esi, eax

    ; Cleaing Pages Region
    mov edi, _kern_pages_begin
    sub edi, 0xC0000000

    mov ecx, _kern_pages_end
    sub ecx, 0xC0000000

    sub ecx, edi
    xor eax, eax
    cld
    rep stosb

    ; Setup Page Directory (Kernel)
    mov edi, _kern_pages_begin
    sub edi, 0xC0000000

    mov eax, _kern_start
    sub eax, 0xC0000000
    and eax, (~PAGE_SHIFT_4M) & 0xFFFFFFFF
    or  eax, PAGE_PRESENT | PAGE_WRITABLE | PAGE_4MB

    mov dword [edi], eax
    mov dword [edi + 768 * 4], eax

    ; Page Recursion
    mov eax, edi
    and eax, (~PAGE_SHIFT_4K) & 0xFFFFFFFF
    or  eax, PAGE_PRESENT | PAGE_WRITABLE

    mov dword [edi + 1023 * 4], eax

    ; Enable Paging
    mov cr3, edi
    mov eax, cr4
    or  eax, (1 << 4)
    mov cr4, eax

    mov eax, cr0
    or  eax, (1 << 31)
    mov cr0, eax

    lea eax, [_init]
    jmp eax

_init:
    ; Ajust Multiboot Pointer
    add ebx, 0xC0000000

    ; Invalidate NULL Address
    mov dword [_kern_pages_begin], 0
    invlpg [0]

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

section .kern_pag nobits alloc noexec write align=4096
global _kern_pages_begin, _kern_pages_end

_kern_pages_begin:
    resb 1024 * 4
_kern_pages_end:
