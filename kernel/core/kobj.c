#include <cps/kobj.h>

extern KObjEntry *const _kobj_begin[];
extern KObjEntry *const _kobj_end[];

void cps_kern_obj_init(void) {
    KObjEntry *entry = NULL;
    for (KObjEntry *const *i = _kobj_begin; i < _kobj_end; i++) {
        entry = *i;
        
        if (entry && entry->klazz && entry->klazz->init) {
            entry->klazz->init(entry);
        }
    }
}