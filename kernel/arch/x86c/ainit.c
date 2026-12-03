#include <arch/init.h>

#include <arch/x86c/gdt.h>
#include <arch/x86c/idt.h>

#include <arch/x86c/i386/pic.h>

void cps_arch_init(void) {
    GDTDescriptor* gdt_desc = cps_gdt_make();
    cps_gdt_load(gdt_desc);

    IDTDescriptor* idt_desc = cps_idt_make();
    cps_idt_load(idt_desc);

    pic_remap(0x20, 0x28);
}
