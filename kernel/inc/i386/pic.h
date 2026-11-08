#ifndef CPS_PIC_LGY_H
#define CPS_PIC_LGY_H

#include <cps/types.h>

void cps_pic_remap(uint8_t mrOffset, uint8_t slvOffset);
void cps_pic_eoi(uint8_t irq);
uint16_t cps_pic_isr_get(void);

#endif // CPS_PIC_LGY_H