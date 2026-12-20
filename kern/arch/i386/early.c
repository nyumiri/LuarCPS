/*
 * CPS Kernel - Early Phase Init - i386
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

#include <kern/boot.h>
#include <kern/main.h>
#include <kern/sio.h>
#include <kern/printb.h>

#include <cps/print.h>

static CPSBootInfo info = {0};

void early_init(uint32_t mb_const, const uint32_t mb_addr) {
    /* TODO: Multiboot Verification & Arch setup */
    (void) mb_const; (void) mb_addr;
    
    /* KPrintf Testing */
    kprintf("Do not print this!\n");
    
    if (cps_early_serial_init() == 0)
        cps_set_kprintf_api(
            cps_early_serial_putc, cps_early_serial_puts, NULL
        );

    int version = 69;

    kprintf("[0.00000] Multiboot Magic: 0x%x\n", mb_const);
    kprintf("[1.00000] Multiboot Info Addr: %p\n", (void*)mb_addr);
    kprintf("[2.00000] Early Initialization Complete!\n");
    kprintf("[3.00000] System Version: %d\n", version);
    kprintf("[4.00000] System Version Addr: %p\n", &version);
    kprintf("[5.00000] Null Pointer: %p\n", NULL);
    kprintf("[6.00000] Hex Thing: %x\n", 0xFF24);

    cps_kern_main(&info);
};