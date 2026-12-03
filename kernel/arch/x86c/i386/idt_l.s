section .text
global cps_idt_load

cps_idt_load:
    mov         eax, [esp + 4]
    lidt        [eax]
    ret