#ifndef CPS_SERIAL_API_H
#define CPS_SERIAL_API_H

#include <cps/kobj.h>
#include <cps/ops/io_ops.h>

typedef struct serial_kobj_t SerialKObj;

struct serial_kobj_t {
    KObjEntry base;
    IWritable *writable;
};

#endif // CPS_SERIAL_API_H