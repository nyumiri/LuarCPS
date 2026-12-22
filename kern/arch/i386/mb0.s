; ----------------------------------------------------------
; CPS Kernel - Multiboot V1 Header - i386
; 
; Copyright (c) 2026, CPS Kernel Contributors.
; All rights reserved.
; 
; SPDX-License-Identifier: BSD-2-Clause
; 
; This software is licensed under the BSD 2-Clause License.
; See the LICENSE file in the root directory for details.
; ----------------------------------------------------------

MBT_ALIGN       equ 1 << 0
MEM_INFO        equ 1 << 1
FLAGS           equ MBT_ALIGN | MEM_INFO
MAGIC           equ 0x1BADB002
CHECKSUM        equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd          MAGIC
    dd          FLAGS
    dd          CHECKSUM