#ifndef CPS_PRINT_H
#define CPS_PRINT_H

int kprintf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif // CPS_PRINT_H