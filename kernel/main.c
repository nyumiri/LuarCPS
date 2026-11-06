#include <driver/serial.h>

void kern_main(unsigned int mbtMagic, void *mbtInfo) {
    (void) mbtMagic; (void) mbtInfo;

    cps_serialDrv_puts(0x3F8, "Hello From COM1\n");
}