#include <arch/gdt.h>
#include <arch/i386/pic.h>
#include <arch/idt.h>

#include <cps/console.h>
#include <cps/kobj.h>

void kern_obj_init(void) {
    KObjEntry *entry = NULL;
    for (KObjEntry *const *i = _kobj_begin; i < _kobj_end; i++) {
        entry = *i;
        if (entry && 
            entry->klazz && entry->klazz->init
        ) {
            entry->klazz->init(entry);
        }
    }
}

void kern_main(unsigned int mbtMagic, void *mbtInfo) {
    (void) mbtMagic; (void) mbtInfo;

    cps_gdt_init();
    
    cps_idt_init();
    cps_idt_load();

    cps_pic_remap(0x20, 0x28);

    kern_obj_init();
    cps_console_write(
        "Hello World From Console\n"
        "Im printing on new console subsystem, now primitive but works\n"
    );
    cps_console_flush();
}