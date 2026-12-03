#ifndef CPS_HAL_IRQ_H
#define CPS_HAL_IRQ_H

#include <cps/types.h>

typedef void (*CPSIrqCallback)(void);

void cps_irq_register(size_t irq, CPSIrqCallback callback);

void cps_irq_enable(void);
void cps_irq_disable(void);

#endif // CPS_HAL_IRQ_H