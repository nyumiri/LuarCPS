#include <arch/early.h>
#include <cps/kobj.h>

void kern_main(unsigned int mbtMagic, void *mbtInfo) {
    (void) mbtMagic; (void) mbtInfo;

    cps_early_init();
    kern_obj_init();
}