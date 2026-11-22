#ifndef CPS_KOBJ_H
#define CPS_KOBJ_H

#include <cps/types.h>

typedef struct kobj_entry_t KObjEntry;
typedef struct kobj_klazz_t KObjKlazz;

struct kobj_klazz_t {
    char id[16];
    void (*init)(KObjEntry *self);
};

struct kobj_entry_t {
    KObjKlazz *klazz;
    const void *const stc_data;
};

extern KObjEntry *const _kobj_begin[];
extern KObjEntry *const _kobj_end[];

#define cps_container_of(MPTR, T, M) ({         \
    const typeof(((T*)0)->M) *__mptr = (MPTR);  \
    (T*)((char*)(__mptr) - offsetof(T, M));     \
})

#define CPS_KOBJ(T) __attribute__((section(".kobj_entry." #T), used))

#endif // CPS_KOBJ_H