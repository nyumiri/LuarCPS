#include <driver/serial.h>
#include <arch/io.h>

int cps_serialDrv_init(uint16_t port) {
    cps_out(port + 1, 0x00);
    
    cps_out(port + 3, 0x80);
    cps_out(port + 0, 0x03);
    cps_out(port + 1, 0x00);
    cps_out(port + 3, 0x03);

    cps_out(port + 2, 0xC7);
    cps_out(port + 4, 0x0B);

    cps_out(port + 4, 0x1E);
    
    cps_out(port, 0xAE);
    if (cps_in(port) != 0xAE) return -1;

    cps_out(port + 4, 0x0F);

    return 0;
}

void cps_serialDrv_write(uint16_t port, uint8_t n) {
    while ((cps_in(port + 5) & 0x20) == 0);
    cps_out(port, n);
}

uint8_t cps_serialDrv_read(uint16_t port) {
    while((cps_in(port + 5) & 1) == 0);
    return cps_in(port);
}

void cps_serialDrv_putc(uint16_t port, char c) {
    if (c == '\n') cps_serialDrv_write(port, '\r');
    cps_serialDrv_write(port, c);
}

void cps_serialDrv_puts(uint16_t port, const char* str) {
    while(*str) cps_serialDrv_putc(port, *str++);
}