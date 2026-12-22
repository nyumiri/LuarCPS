/*
 * CPS Kernel - Interrupt Service Routine - i386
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

#include <cps/types.h>
#include <cps/print.h>
#include <cps/hal/cpu.h>

struct frame {
    uint32_t    edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t    int_id, err;
    uint32_t    eip, cs, eflags;
} __attribute__((packed));

typedef struct frame IRQFrame;

void x86_handler(IRQFrame *frame) {
    if (frame->int_id < 20) {
        kprintf("\nEPIC: Interrupt ID: %d\n", frame->int_id);
        kprintf("EPIC: Error Code: %d\n", frame->err);
        kprintf("EPIC: EIP %p CS %p EFLAGS %p\n", (void*)frame->eip, (void*)frame->cs, (void*)frame->eflags);
        kprintf("EPIC: EAX 0x%x EBX 0x%x ECX 0x%x EDX 0x%x\n", frame->eax, frame->ebx, frame->ecx, frame->edx);
        
        switch (frame->int_id) {
            case 0:
                kprintf("[PANIC]: Division by Zero!!");
                kprintf(" System Exception, halting...\n");
                for (;;) cps_cpu_halt();
            case 13:
                kprintf("[PANIC]: General Fault, What you mean?");
                kprintf(" System Exception, halting...\n");
                for (;;) cps_cpu_halt();
            default:
                kprintf("[PANIC]: Kernel Panic!");
                kprintf(" System Exception, halting...\n");
                for (;;) cps_cpu_halt();
        }
    }
}