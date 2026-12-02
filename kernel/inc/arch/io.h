#ifndef CPS_IO_H
#define CPS_IO_H

#include <cps/types.h>

extern uint8_t cps_in(uint16_t port);
extern void cps_out(uint16_t port, uint8_t c);
extern void cps_io_wait();

#endif // CPS_IO_H