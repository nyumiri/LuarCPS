#ifndef CPS_MULTIBOOT_H
#define CPS_MULTIBOOT_H

#include <cps/types.h>

typedef struct multiboot_info MultibootInfo;
typedef struct cps_memory_entry CPSMemoryEntry;

struct cps_memory_entry {
    uint32_t type;
    uint32_t addr;
    uint32_t size;
};

const MultibootInfo *cps_multiboot_extract(uint32_t mbt_const, const void *mbt_info);

int cps_multiboot_memmap_iter(const MultibootInfo *info, CPSMemoryEntry *out, size_t *i, size_t *result);

#endif // CPS_MULTIBOOT_H