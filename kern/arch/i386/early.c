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

static CPSBootInfo info = {0};

void early_init(uint32_t mb_const, const uint32_t mb_addr) {
    /* TODO: Multiboot Verification & Arch/HAL setup */
    (void) mb_const; (void) mb_addr;

    cps_early_serial_init();
    cps_kern_main(&info);
};