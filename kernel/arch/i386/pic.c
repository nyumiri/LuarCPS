#include <i386/pic.h>
#include <cps/io.h>

#define PIC_MR_COMMAND                  0x20
#define PIC_MR_DATA                     (PIC_MR_COMMAND + 1)

#define PIC_SLV_COMMAND                 0xA0
#define PIC_SLV_DATA                    (PIC_SLV_COMMAND + 1)

#define ICW1_ICW4	                    0x01
#define ICW1_INIT	                    0x10
#define ICW4_8086	                    0x01
#define CASCADE_IRQ                     0x02

#define PIC_ISR                         0x0B

void cps_pic_remap(uint8_t mrOffset, uint8_t slvOffset) {
    cps_out(PIC_MR_COMMAND, ICW1_INIT | ICW1_ICW4);
	cps_io_wait();
	
    cps_out(PIC_MR_COMMAND, ICW1_INIT | ICW1_ICW4);
	cps_io_wait();
	
    cps_out(PIC_MR_DATA, mrOffset);
	cps_io_wait();
	
    cps_out(PIC_SLV_DATA, slvOffset);
	cps_io_wait();
	
    cps_out(PIC_MR_DATA, 1 << CASCADE_IRQ);
    cps_io_wait();

	cps_out(PIC_SLV_DATA, CASCADE_IRQ);
	cps_io_wait();
	
	cps_out(PIC_MR_DATA, ICW4_8086);
	cps_io_wait();
	
    cps_out(PIC_SLV_DATA, ICW4_8086);
	cps_io_wait();

	cps_out(PIC_MR_DATA, 0xFF);
	cps_out(PIC_SLV_DATA, 0xFF);
}

uint16_t cps_pic_isr_get(void) {
    cps_out(PIC_MR_COMMAND, PIC_ISR);
    cps_out(PIC_SLV_COMMAND, PIC_ISR);

    return (cps_in(PIC_SLV_COMMAND) << 8 | cps_in(PIC_MR_COMMAND));
}

void cps_pic_eoi(uint8_t irq) {
    int i = irq - 0x20;
    uint8_t pic_isr = 0;
    
    switch (i) {
        case 7:
            pic_isr = cps_pic_isr_get() & 0xFF;
            if (pic_isr & 0x80) cps_out(PIC_MR_COMMAND, 0x20);
            break;
        case 15:
            pic_isr = (cps_pic_isr_get() >> 8) & 0xFF;
            if (pic_isr & 0x80) cps_out(PIC_SLV_COMMAND, 0x20);
            cps_out(PIC_MR_COMMAND, 0x20);
            break;
        default:
            if (i >= 8) cps_out(PIC_SLV_COMMAND, 0x20);
            cps_out(PIC_MR_COMMAND, 0x20);
            break;
    }
}