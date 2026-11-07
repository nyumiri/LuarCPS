#ifndef CPS_SERIAL_DRV_H
#define CPS_SERIAL_DRV_H

#include <cps/types.h>

int cps_serialDrv_init(uint16_t port);

void cps_serialDrv_write(uint16_t port, uint8_t n);
uint8_t cps_serialDrv_read(uint16_t port);

void cps_serialDrv_putc(uint16_t port, char c);
void cps_serialDrv_puts(uint16_t port, const char* str);

#endif // CPS_SERIAL_DVR_H