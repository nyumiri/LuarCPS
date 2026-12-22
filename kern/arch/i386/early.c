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

#include <cps/hal/cpu.h>
#include <cps/print.h>

static CPSBootInfo info = {0};

void early_init(uint32_t mb_const, const uint32_t mb_addr) {
    /* TODO: Multiboot Verification */
    (void) mb_const; (void) mb_addr;
    
    if (cps_early_serial_init() == 0)
        cps_set_kprintf_api(cps_early_serial_putc, cps_early_serial_puts, NULL);

    kprintf("[0.00000] CPS: CPU Init Phase\n");
    cps_cpu_early_init();
    kprintf("[0.10000] CPS: Early Boot Complete\n");

    cps_kern_main(&info);
};