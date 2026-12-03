#include <cps/hal/io.h>
#include <arch/x86c/io.h>

uint8_t cps_inb(uint16_t port) {
    return inb(port);
}

uint16_t cps_inw(uint16_t port) {
    return inw(port);
}

void cps_outb(uint16_t port, uint8_t value) {
    outb(port, value);
}

void cps_outw(uint16_t port, uint16_t value) {
    outw(port, value);
}

