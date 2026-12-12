/*
 * CPS Kernel - x86 Family Interrupt Service Routine - i386
 *
 * Copyright (c) 2026, LuarCPS Contributors.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 * 
 * This Software is Licensed by BSD 2-Clause License.
 * See Details on LICENSE file localized in Repository Root.
 * 
 */

#include "../isrh.h"

#include <arch/x86c/i386/pic.h>
#include <cps/hal/irq.h>
#include <cps/print.h>

struct cps_int_frame {
    uint32_t    edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t    int_id, err;
    uint32_t    eip, cs, eflags;
} __attribute__((packed));

static CPSIrqCallback irq_callback[16] = { 0 };

void cps_irq_register(size_t irq, CPSIrqCallback callback) {
    if (irq >= 16) return;
    irq_callback[irq] = callback;
}

void cps_isr_handler(CPSInterruptFrame* frame) {
    if (frame->int_id < 20) {
        kprintf("\nEPIC: Interrupt ID: %d\n", frame->int_id);
        kprintf("EPIC: Error Code: %d\n", frame->err);
        kprintf("EPIC: EIP %p CS %p EFLAGS %p\n", frame->eip, frame->cs, frame->eflags);
        kprintf("EPIC: EAX 0x%x EBX 0x%x ECX 0x%x EDX 0x%x\n", frame->eax, frame->ebx, frame->ecx, frame->edx);
        switch (frame->int_id) {
            case 0:
                kprintf("[PANIC]: Division by Zero!!");
                kprintf(" System Exception, halting...\n");
                for(;;) __asm__ volatile("hlt");
            case 13:
                kprintf("[PANIC]: General Fault, What you mean?");
                kprintf(" System Exception, halting...\n");
                for(;;) __asm__ volatile("hlt");
            default:
                kprintf("[PANIC]: Kernel Panic *-*");
                kprintf(" System Exception, halting...\n");
                for(;;) __asm__ volatile("hlt");
        }
    }
    else if (frame->int_id >= 32 && frame->int_id <= 47) {
        uint8_t irq = frame->int_id - 32;
        if (irq_callback[irq]) irq_callback[irq]();
        
        pic_eoi(frame->int_id);
    }
}
