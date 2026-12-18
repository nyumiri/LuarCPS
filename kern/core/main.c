/*
 * CPS Kernel - Kernel Main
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

#include <kern/main.h>

void cps_kern_main(const CPSBootInfo *info) {
    (void)info;

    uint16_t volatile *vga = (volatile uint16_t*) 0xC00B8000;
    
    // Vibecoded trash for testing
    vga[0] = (0x0F << 8) | 'H';
    vga[1] = (0x0F << 8) | 'e';
    vga[2] = (0x0F << 8) | 'l';
    vga[3] = (0x0F << 8) | 'l';
    vga[4] = (0x0F << 8) | 'o';
    vga[5] = 0x0A20;
    vga[6] = 0x0A57;
    vga[7] = 0x0A6F;
    vga[8] = 0x0A72;
    vga[9] = 0x0A6C;
    vga[10] = 0x0A64;
    vga[11] = 0x0C21;
}