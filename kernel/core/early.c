#include <cps/early.h>
#include <cps/hal/irq.h>

int cps_kern_early(uint32_t mbtMagic, void *mbtInfo) {
    (void) mbtMagic;
    (void) mbtInfo;

    cps_irq_enable();

    return 0;
}