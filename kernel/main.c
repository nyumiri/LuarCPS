#include <driver/serial.h>

#include <arch/gdt.h>
#include <arch/i386/pic.h>
#include <arch/idt.h>

void kern_main(unsigned int mbtMagic, void *mbtInfo) {
    (void) mbtMagic; (void) mbtInfo;

    cps_gdt_init();
    cps_serialDrv_puts(0x3F8, "[CPS:000001] GDT Init - OK.\n");
    
    cps_idt_init();
    cps_idt_load();
    cps_serialDrv_puts(0x3F8, "[CPS:000002] Interrupts - OK.\n");

    cps_pic_remap(0x20, 0x28);
    cps_serialDrv_puts(0x3F8, "[CPS:000003] Welcome to LuarCPS.\n");
}