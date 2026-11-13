#include <cps/types.h>
#include <arch/i386/pic.h>
#include <driver/serial.h>

struct cps_int_regs_t {
    uint32_t    edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t    intId, err;
    uint32_t    eip, cs, eflags;
} __attribute__((packed));

typedef struct cps_int_regs_t CPSInterruptFrame;

void cps_isr_handler(CPSInterruptFrame* frame) {
    if (frame->intId < 20) {
        switch (frame->intId) {
            case 0:
                cps_serialDrv_puts(0x3F8, "[PANIC]: Division by Zero!!");
                cps_serialDrv_puts(0x3F8, " System Exception, halting...\n");
                for(;;) __asm__ volatile("hlt");
            case 13:
                cps_serialDrv_puts(0x3F8, "[PANIC]: General Fault, What you mean?");
                cps_serialDrv_puts(0x3F8, " System Exception, halting...\n");
                for(;;) __asm__ volatile("hlt");
            default:
                cps_serialDrv_puts(0x3F8, "[PANIC]: Kernel Panic *-*");
                cps_serialDrv_puts(0x3F8, " System Exception, halting...\n");
                for(;;) __asm__ volatile("hlt");
        }
    }
    else if (frame->intId >= 32 && frame->intId <= 47) {
        cps_pic_eoi(frame->intId);
    }
}