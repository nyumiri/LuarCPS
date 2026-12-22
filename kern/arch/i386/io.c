/*
 * CPS Kernel - I/O Implementation - i386
 * 
 * Copyright (c) 2026, CPS Kernel Contributors.
 * All rights reserved.
 * 
 * SPDX-License-Identifier: BSD-2-Clause
 * 
 * This software is licensed under the BSD 2-Clause License.
 * See the LICENSE file in the root directory for details.
 *
 */

#include <arch/io.h>

void cps_outb(uint16_t addr, uint8_t data) {
    __asm__ volatile (
        "outb %1, %0"
        :
        : "Nd" (addr), "a" (data)
    );
}

void cps_outw(uint16_t addr, uint16_t data) {
    __asm__ volatile (
        "outw %1, %0"
        :
        : "Nd" (addr), "a" (data)
    );
}

uint8_t cps_inb(uint16_t addr) {
    uint8_t data = 0;

    __asm__ volatile (
        "inb %1, %0"
        : "=a" (data)
        : "Nd" (addr)
    );

    return data;
}

uint16_t cps_inw(uint16_t addr) {
    uint16_t data = 0;

    __asm__ volatile (
        "inw %1, %0"
        : "=a" (data)
        : "Nd" (addr)
    );

    return data;
}