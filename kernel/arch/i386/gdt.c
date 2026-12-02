#include <arch/gdt.h>

struct gdt_entry_t {
    uint16_t addr_limitL;
    uint16_t addr_baseL;
    uint8_t addr_baseM;
    uint8_t accs;
    uint8_t shr_lmtH_flgs;
    uint8_t addr_baseH;
} __attribute__((packed));

struct gdt_descriptor_t {
    uint16_t size;
    uint32_t addr;
} __attribute__((packed));

static struct gdt_entry_t gentries[3];

static struct gdt_descriptor_t gdt_d = {
    .addr = (uint32_t)&gentries,
    .size = (sizeof(struct gdt_entry_t) * 3 - 1)
};

static void cps_gdt_declare(size_t i, uint32_t base, 
    uint32_t limit, uint8_t access, uint8_t flags) {
    struct gdt_entry_t *table = &gentries[i];

    table->addr_limitL = limit & 0xFFFF;
    table->addr_baseL = base & 0xFFFF;
    table->addr_baseM = (base >> 16) & 0xFF;
    table->accs = access;
    table->shr_lmtH_flgs = (limit >> 16) & 0x0F;
    table->shr_lmtH_flgs |= (flags & 0x0F) << 4;
}

extern void cps_gdt_flush(void *gdt_desc);

void cps_gdt_init() {
    cps_gdt_declare(0, 0, 0, 0, 0);
    cps_gdt_declare(1, 0, 0xFFFFF, 0x9A, 0xC);
    cps_gdt_declare(2, 0, 0xFFFFF, 0x92, 0xC);

    cps_gdt_flush(&gdt_d);
}