#ifndef ISR_HANDLER_H
#define ISR_HANDLER_H

typedef struct cps_int_frame_t CPSInterruptFrame;

void cps_isr_handler(CPSInterruptFrame* frame);

#endif // ISR_HANDLER_H