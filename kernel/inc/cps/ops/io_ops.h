#ifndef CPS_IO_OPS_H
#define CPS_IO_OPS_H

#include <cps/types.h>

typedef struct writable_op_t IWritable;
typedef struct readable_op_t IReadable;

struct writable_op_t {
    ssize_t (*write)(IWritable **self, const void *buf, size_t count);
};

struct readable_op_t {
    ssize_t (*read)(IReadable **self, void *buf, size_t count);
};

#endif // CPS_IO_OPS_H