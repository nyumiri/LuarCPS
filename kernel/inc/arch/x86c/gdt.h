#ifndef CPS_GDT_H
#define CPS_GDT_H

typedef struct gdt_entry_t GDTEntry;
typedef struct gdt_descriptor_t GDTDescriptor;

GDTDescriptor *cps_gdt_make(void);
void cps_gdt_load(GDTDescriptor *gdt_desc);

#endif // CPS_GDT_H