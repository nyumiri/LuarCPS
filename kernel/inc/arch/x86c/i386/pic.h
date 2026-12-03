#ifndef CPS_PIC_LGY_H
#define CPS_PIC_LGY_H

#include <cps/types.h>

void pic_remap(uint8_t mrOffset, uint8_t slvOffset);
void pic_eoi(uint8_t irq);

#endif // CPS_PIC_LGY_H