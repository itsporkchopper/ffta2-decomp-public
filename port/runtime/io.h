/* The ARM9's I/O registers (docs/native/design.md "Runtime"): the game's
 * register accesses (khdays_io_load/store) reach this model. */
#ifndef PORT_IO_H
#define PORT_IO_H

#include "khdays_references.h"

#define IO_SIZE 0x2000u /* 0x04000000-0x04001fff, both engines */
extern unsigned char io_regs[IO_SIZE];
#define IO8(o) (*(volatile unsigned char *)(io_regs + (o)))
#define IO16(o) (*(volatile unsigned short *)(io_regs + (o)))
#define IO32(o) (*(volatile unsigned int *)(io_regs + (o)))

/* interrupts: IF bits (raised by the model; IME/IE/IF are the game's) */
enum { IRQ_VBLANK = 1u << 0, IRQ_HBLANK = 1u << 1, IRQ_VCOUNT = 1u << 2, IRQ_TIMER0 = 1u << 3,
       IRQ_DMA0 = 1u << 8, IRQ_KEY = 1u << 12, IRQ_IPCSYNC = 1u << 16, IRQ_IPC_SEND_EMPTY = 1u << 17,
       IRQ_IPC_RECV = 1u << 18, IRQ_CARD_DONE = 1u << 19, IRQ_GXFIFO = 1u << 21 };
void io_raise(unsigned int irq);

void io_reset(void);
/* Publish the LCD line and return the interrupts generated at this edge. */
unsigned int io_set_line(unsigned int line);
/* VBlank started: VBlank DMA */
void io_vblank(void);
/* Complete display capture and prepare geometry for the next visible frame. */
void io_finish_vblank(void);
void io_hblank(void);
/* buttons, active high: A B Select Start Right Left Up Down R L (bits 0-9) */
void io_set_keys(unsigned int keys);
/* timers: advance by `cycles` of the 33.514 MHz bus clock */
void io_timers_advance(unsigned long long cycles);
/* Cycles until the next timer overflow generating an IRQ in irq_mask, or ~0. */
unsigned long long io_timers_next(unsigned int irq_mask);
/* the ARM7 queues a word for the ARM9's receive FIFO (arm7.c) */
void io_ipc_push(unsigned int word);
/* the ARM7's sync output (IPCSYNC bits 0-3 as the ARM9 reads them) */
void io_ipc_set_sync(unsigned int value);

#endif
