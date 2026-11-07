section .text
global cps_gdt_flush

cps_gdt_flush:
    mov         eax, [esp + 4]
    lgdt        [eax]
    jmp         0x08:_reload_segs

_reload_segs:
    mov         ax, 0x10
    mov         ds, ax
    mov         es, ax
    mov         fs, ax
    mov         gs, ax
    mov         ss, ax
    ret