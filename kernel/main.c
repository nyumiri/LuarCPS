#include <stdint.h>

void kern_main(uint32_t mbtMagic, void* mbtInfo) {
    (void) mbtMagic;
    (void) mbtInfo;

    uint16_t *vga = (uint16_t*) 0xB8000;
    vga[0] = 0x2F4F;
    vga[1] = 0x2F4B;
}