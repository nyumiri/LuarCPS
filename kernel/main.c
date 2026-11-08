#include <driver/serial.h>
#include <cps/gdt.h>
#include <i386/pic.h>
#include <cps/idt.h>

void kern_main(unsigned int mbtMagic, void *mbtInfo) {
    (void) mbtMagic; (void) mbtInfo;

    cps_gdt_init();
    
    cps_idt_init();
    cps_idt_load();

    cps_pic_remap(0x20, 0x28);
    cps_serialDrv_puts(0x3F8, "Hello From COM1\n");

    int res = 0;
    int error = 10 / res;
}