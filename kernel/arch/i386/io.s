section .text
global cps_in, cps_out

cps_in:
    mov     dx, [esp + 4]
    in      al, dx
    ret

cps_out:
    mov     dx, [esp + 4]
    mov     al, [esp + 8]
    out     dx, al
    ret