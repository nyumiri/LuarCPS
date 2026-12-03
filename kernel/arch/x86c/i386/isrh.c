#include "../isrh.h"

#include <arch/x86c/i386/pic.h>
#include <cps/hal/irq.h>
#include <cps/print.h>

struct cps_int_frame_t {
    uint32_t    edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t    intId, err;
    uint32_t    eip, cs, eflags;
} __attribute__((packed));

static CPSIrqCallback irq_callback[16] = { 0 };

void cps_irq_register(size_t irq, CPSIrqCallback callback) {
    if (irq >= 16) return;
    irq_callback[irq] = callback;
}

void cps_isr_handler(CPSInterruptFrame* frame) {
    if (frame->intId < 20) {
        kprintf("\nEPIC: Interrupt ID: %d\n", frame->intId);
        kprintf("EPIC: Error Code: %d\n", frame->err);
        kprintf("EPIC: EIP %p CS %p EFLAGS %p\n", frame->eip, frame->cs, frame->eflags);
        kprintf("EPIC: EAX 0x%x EBX 0x%x ECX 0x%x EDX 0x%x\n", frame->eax, frame->ebx, frame->ecx, frame->edx);
        switch (frame->intId) {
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
    else if (frame->intId >= 32 && frame->intId <= 47) {
        uint8_t irq = frame->intId - 32;
        if (irq_callback[irq]) irq_callback[irq]();
        
        pic_eoi(frame->intId);
    }
}
