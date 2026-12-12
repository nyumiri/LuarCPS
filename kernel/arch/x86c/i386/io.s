; ----------------------------------------------------------
; CPS Kernel - x86 Family I/O - i386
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
global inb, inw

inb:
    mov     dx, [esp + 4]
    in      al, dx
    ret

inw:
    mov     dx, [esp + 4]
    in      ax, dx
    ret

global outb, outw

outb:
    mov     dx, [esp + 4]
    mov     al, [esp + 8]
    out     dx, al
    ret

outw:
    mov     dx, [esp + 4]
    mov     ax, [esp + 8]
    out     dx, ax
    ret
    