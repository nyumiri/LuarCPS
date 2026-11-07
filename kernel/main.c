#include <driver/serial.h>
#include <sys/gdt.h>

void kern_main(unsigned int mbtMagic, void *mbtInfo) {
    (void) mbtMagic; (void) mbtInfo;

    cps_gdt_init();
    cps_serialDrv_puts(0x3F8, "Hello From COM1\n");
}