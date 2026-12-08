; ----------------------------------------------------------
; CPS Kernel - Multiboot v1 Header - i386
; 
; Copyright (c) 2026, LuarCPS Contributors.
; All rights reserved.
; 
; SPDX-License-Identifier: BSD-2-Clause
;  
; This Software is Licensed by BSD 2-Clause License.
; See Details on LICENSE file localized in Repository Root.
; ----------------------------------------------------------

MBT_ALIGN       equ 1 << 0
MEM_INFO        equ 1 << 1
FLAGS           equ MBT_ALIGN | MEM_INFO
MAGIC           equ 0x1BADB002
CHECKSUM        equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM