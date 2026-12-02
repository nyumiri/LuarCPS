#include <arch/idt.h>
#include <cps/types.h>

struct idt_entry_t {
    uint16_t offsetL;
    uint16_t segmtC;
    uint8_t rsvd;
    uint8_t attr;
    uint16_t offsetH;
} __attribute__((packed));

typedef struct idt_entry_t IDTEntry;

static IDTEntry ientries[256];

struct idt_descriptor_t {
    uint16_t size;
    uint32_t addr;
} __attribute__((packed));

typedef struct idt_descriptor_t IDTDescriptor;

static IDTDescriptor idt_desc = {
    .size = (sizeof(IDTEntry) * 256) - 1,
    .addr = (uint32_t) &ientries
};

extern uint32_t _idt_table[];

static void _idt_declare(size_t i, uint32_t isrAddr, uint16_t segC, uint8_t attr) {
    IDTEntry* entry = &ientries[i];

    entry->offsetL = isrAddr & 0xFFFF;
    entry->segmtC = segC;
    entry->attr = attr;
    entry->offsetH = (isrAddr >> 16) & 0xFFFF;
}

extern void _idt_reload(void* idt_d);

void cps_idt_init(void) {
    size_t i;
    
    // Mapped Exceptions & Interrupts
    for (i = 0; i < 20; i++) {
        if (i == 15) {
            _idt_declare(15, 0, 0, 0);
            continue;
        }
        _idt_declare(i, _idt_table[i], 0x08, 0x8E);
    }
    
    // Reserved
    for (i = 20; i < 32; i++) _idt_declare(i, 0, 0, 0);
}

void cps_idt_load(void) {
    _idt_reload(&idt_desc);
}