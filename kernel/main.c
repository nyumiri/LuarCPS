#include <arch/early.h>

#include <cps/kobj.h>
#include <cps/print.h>

void kern_main(unsigned int mbtMagic, void *mbtInfo) {
    cps_early_init();
    kern_obj_init();

    asm volatile("sti");

    kprintf("[0.00000] Multiboot Magic: 0x%x\n", mbtMagic);
    kprintf("[1.00000] Multiboot Info Addr: %p\n", mbtInfo);

    int version = 45;

    kprintf("[2.00000] Early Initialization Complete!\n");
    kprintf("[3.00000] System Version: %d\n", version);
    kprintf("[4.00000] System Version Addr: %p\n", &version);
    kprintf("[5.00000] Null Pointer: %p\n", NULL);
    kprintf("[6.00000] Hex Thing: %x\n", 0xFF24);
}