#include <arch/x86c/i386/pic.h>
#include <arch/x86c/io.h>

#define PICMST_CMD 0x20
#define PICSLV_CMD 0xA0

#define IO_WAIT outb(0x80, 0)

static uint16_t pic_isr_get(void) {
    outb(PICMST_CMD, 0x0B);
    IO_WAIT;
    uint8_t mst_isr = inb(PICMST_CMD);

    outb(PICSLV_CMD, 0x0B);
    IO_WAIT;
    uint8_t slv_isr = inb(PICSLV_CMD);

    return (mst_isr | (slv_isr << 8));
}

void pic_remap(uint8_t mrOffset, uint8_t slvOffset) {
    // PIC ICW 1
    outb(PICMST_CMD, 0x11);
    IO_WAIT;
    
    outb(PICSLV_CMD, 0x11);
    IO_WAIT;

    // PIC ICW 2
    outb(PICMST_CMD + 1, mrOffset);
    IO_WAIT;

    outb(PICSLV_CMD + 1, slvOffset);
    IO_WAIT;

    // PIC ICW 3
    outb(PICMST_CMD + 1, 0x04);
    IO_WAIT;

    outb(PICSLV_CMD + 1, 0x02);
    IO_WAIT;

    // PIC ICW 4
    outb(PICMST_CMD + 1, 0x01);
    IO_WAIT;

    outb(PICSLV_CMD + 1, 0x01);
    IO_WAIT;

    // Masking (Disable all IRQ)
    outb(PICMST_CMD + 1, 0xFF);
    IO_WAIT;
    outb(PICSLV_CMD + 1, 0xFF);
}

void pic_eoi(uint8_t irq) {
    int i = irq - 0x20;
    uint8_t pic_isr = 0;
    
    switch (i) {
        case 7:
            pic_isr = pic_isr_get() & 0xFF;
            if (pic_isr & 0x80) outb(PICMST_CMD, 0x20);
            break;
        case 15:
            pic_isr = (pic_isr_get() >> 8) & 0xFF;
            if (pic_isr & 0x80) outb(PICSLV_CMD, 0x20);
            outb(PICMST_CMD, 0x20);
            break;
        default:
            if (i >= 8) outb(PICSLV_CMD, 0x20);
            outb(PICMST_CMD, 0x20);
            break;
    }
}