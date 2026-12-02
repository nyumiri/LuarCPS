#include <cps/types.h>

#include <cps/print.h>
#include <arch/i386/pic.h>

struct cps_int_regs_t {
    uint32_t    edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t    intId, err;
    uint32_t    eip, cs, eflags;
} __attribute__((packed));

typedef struct cps_int_regs_t CPSInterruptFrame;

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
        cps_pic_eoi(frame->intId);
    }
}
