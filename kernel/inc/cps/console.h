#ifndef CPS_CONSOLE_H
#define CPS_CONSOLE_H

#include <cps/ops/io_ops.h>

typedef struct cps_console_t CPSConsole;

struct cps_console_t {
    char name[16];
    IWritable** writable;
    CPSConsole *next;
};

void cps_console_register(CPSConsole *entry);
void cps_console_flush(void);

ssize_t cps_console_write(const char *buf, size_t len);

#endif // CPS_CONSOLE_H