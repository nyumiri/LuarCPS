#include <cps/hal/irq.h>

void cps_irq_enable(void) { asm inline("sti"); }
void cps_irq_disable(void) { asm inline("cli"); }