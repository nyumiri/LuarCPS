#include <arch/i386/pic.h>
#include <arch/io.h>

#define PICMST_CMD 0x20
#define PICSLV_CMD 0xA0

void cps_pic_remap(uint8_t mrOffset, uint8_t slvOffset) {
    // PIC ICW 1
    cps_out(PICMST_CMD, 0x11);
    cps_io_wait();
    
    cps_out(PICSLV_CMD, 0x11);
    cps_io_wait();

    // PIC ICW 2
    cps_out(PICMST_CMD + 1, mrOffset);
    cps_io_wait();

    cps_out(PICSLV_CMD + 1, slvOffset);
    cps_io_wait();

    // PIC ICW 3
    cps_out(PICMST_CMD + 1, 0x04);
    cps_io_wait();

    cps_out(PICSLV_CMD + 1, 0x02);
    cps_io_wait();

    // PIC ICW 4
    cps_out(PICMST_CMD + 1, 0x01);
    cps_io_wait();

    cps_out(PICSLV_CMD + 1, 0x01);
    cps_io_wait();

    // Masking (Disable all IRQ)
    cps_out(PICMST_CMD + 1, 0xFF);
    cps_io_wait();
    cps_out(PICSLV_CMD + 1, 0xFF);
}

uint16_t cps_pic_isr_get(void) {
    cps_out(PICMST_CMD, 0x0B);
    cps_io_wait();
    uint8_t mst_isr = cps_in(PICMST_CMD);

    cps_out(PICSLV_CMD, 0x0B);
    cps_io_wait();
    uint8_t slv_isr = cps_in(PICSLV_CMD);

    return (mst_isr | (slv_isr << 8));
}

void cps_pic_eoi(uint8_t irq) {
    int i = irq - 0x20;
    uint8_t pic_isr = 0;
    
    switch (i) {
        case 7:
            pic_isr = cps_pic_isr_get() & 0xFF;
            if (pic_isr & 0x80) cps_out(PICMST_CMD, 0x20);
            break;
        case 15:
            pic_isr = (cps_pic_isr_get() >> 8) & 0xFF;
            if (pic_isr & 0x80) cps_out(PICSLV_CMD, 0x20);
            cps_out(PICMST_CMD, 0x20);
            break;
        default:
            if (i >= 8) cps_out(PICSLV_CMD, 0x20);
            cps_out(PICMST_CMD, 0x20);
            break;
    }
}