section .text
global cps_in, cps_out, cps_io_wait

cps_in:
    mov     dx, [esp + 4]
    in      al, dx
    ret

cps_out:
    mov     dx, [esp + 4]
    mov     al, [esp + 8]
    out     dx, al
    ret

cps_io_wait:
    mov     al, 0x00
    out     0x80, al
    ret