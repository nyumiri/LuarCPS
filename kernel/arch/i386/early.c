#include <arch/early.h>

#include <arch/gdt.h>
#include <arch/i386/pic.h>
#include <arch/idt.h>

void cps_early_init(void) {
    cps_gdt_init();
    
    cps_idt_init();
    cps_idt_load();

    cps_pic_remap(0x20, 0x28);
}