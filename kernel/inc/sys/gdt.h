#ifndef CPS_GDT_H
#define CPS_GDT_H

#include <sys/types.h>
#include <stdint.h>

void cps_gdt_declare(size_t i, uint32_t base, 
    uint32_t limit, uint8_t access, uint8_t flags);

void cps_gdt_init();

#endif // CPS_GDT_H