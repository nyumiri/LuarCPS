#include <driver/serial/serialAPI.h>

#include <arch/io.h>
#include <cps/mem.h>
#include <cps/console.h>

#define COM1 0x3F8

/* Console Subsystem API */

static CPSConsole s_entry = {0};

/* Internal Funcs */

static int s_uart_setup(uint16_t port) {
    cps_out(port + 1, 0x00);
    
    cps_out(port + 3, 0x80);
    cps_out(port + 0, 0x03);
    cps_out(port + 1, 0x00);
    cps_out(port + 3, 0x03);

    cps_out(port + 2, 0xC7);
    cps_out(port + 4, 0x0B);

    cps_out(port + 4, 0x1E);
    
    cps_out(port, 0xAE);
    if (cps_in(port) != 0xAE) return -1;

    cps_out(port + 4, 0x0F);

    return 0;
}

static void s_uart_write(uint16_t port, uint8_t n) {
    while ((cps_in(port + 5) & 0x20) == 0);
    cps_out(port, n);
}

static uint8_t s_uart_read(uint16_t port) {
    while((cps_in(port + 5) & 1) == 0);
    return cps_in(port);
}

/* Internal Structs */

typedef struct serial_const_t SerialDataCNST;

struct serial_const_t {
    uint16_t port;
};

/* Interface Ops */

static ssize_t serial_write(IWritable** self, const void *buf, size_t count) {
    (void)count;

    SerialKObj *s_instance = cps_container_of(self, SerialKObj, writable);
    KObjKlazz *s_klazz = (s_instance->base.klazz);
    const SerialDataCNST *s_data = (const SerialDataCNST*) (s_instance->base.stc_data);

    const char *id = s_klazz->id;
    uint16_t port = s_data->port;

    // Print Serial ID
    s_uart_write(port, '[');
    while(*id) s_uart_write(port, *id++);
    s_uart_write(port, ']');
    s_uart_write(port, ' ');

    // Write Console Buffer
    const char *cbuf = buf;
    while (*cbuf) {
        if (*cbuf == '\n') s_uart_write(port, '\r');
        s_uart_write(port, *cbuf++);
    }

    return 0;
}

/* Class Ops */

static void serial_init(KObjEntry *self) {
    const SerialDataCNST *s_data = (const SerialDataCNST*) self->stc_data;

    SerialKObj *s_instance = (SerialKObj*) self;
    const KObjKlazz *s_klazz = self->klazz;

    if (s_uart_setup(s_data->port) < 0) return;
    
    memcpy(s_entry.name, s_klazz->id, 16);
    s_entry.writable = &s_instance->writable;
    cps_console_register(&s_entry);
}

/* Declaration */

static const SerialDataCNST s_data = { .port = COM1 };
static IWritable s_writable = { .write = serial_write };

static KObjKlazz s_class = {
    .id = "COM Serial",
    .init = serial_init
};

static SerialKObj s_instance = {
    .base.klazz = &s_class,
    .base.stc_data = (const void*) &s_data,
    .writable = &s_writable
};

static KObjEntry *const serial CPS_KOBJ(SerialKObj) = (KObjEntry*) &s_instance;