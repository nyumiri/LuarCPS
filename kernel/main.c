#include <cps/early.h>
#include <cps/print.h>
#include <cps/kobj.h>

#include <arch/init.h>

void cps_kern_main(uint32_t mbtMagic, void *mbtInfo) {    
    cps_arch_init();
    cps_kern_obj_init();

    kprintf("[0.00000] Multiboot Magic: 0x%x\n", mbtMagic);
    kprintf("[1.00000] Multiboot Info Addr: %p\n", mbtInfo);

    if (cps_kern_early(mbtMagic, mbtInfo) < 0) {
        // TODO: Panic
        for(;;) __asm__ volatile("hlt");
    };

    int version = 45;

    kprintf("[2.00000] Early Initialization Complete!\n");
    kprintf("[3.00000] System Version: %d\n", version);
    kprintf("[4.00000] System Version Addr: %p\n", &version);
    kprintf("[5.00000] Null Pointer: %p\n", NULL);
    kprintf("[6.00000] Hex Thing: %x\n", 0xFF24);
}