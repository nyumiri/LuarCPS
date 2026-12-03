#ifndef CPS_IDT_H
#define CPS_IDT_H

typedef struct idt_entry_t IDTEntry;
typedef struct idt_descriptor_t IDTDescriptor;

IDTDescriptor *cps_idt_make(void);
void cps_idt_load(IDTDescriptor *idt_desc);

#endif // CPS_IDT_H