/* Time (events.c): the display's lines and the timers advance only where
 * the game waits, so a run is deterministic. */
#ifndef PORT_EVENTS_H
#define PORT_EVENTS_H

#define BUS_HZ 33513982u
#define LINE_CYCLES 2130u
#define LINES 263u

/* wait until an interrupt is pending (OS_Halt), then take it */
void events_halt(void);
/* let `cycles` bus cycles pass (spin waits), taking interrupts as they come */
void events_spin(unsigned long long cycles);
/* let time pass until the display reaches line 0 (no interrupts taken) */
void events_wait_line0(void);
/* Deliver pending interrupts in priority order if the CPU allows them.
 * A source which reasserts after delivery stays pending for the next poll. */
void events_poll(void);
/* the interrupt's dispatch ends with a thread switch (port/hal/os.c) */
void events_irq_exit(void);
int events_in_irq(void);
unsigned long long events_frame(void);
unsigned long long events_now(void); /* bus cycles since boot */
/* Called at VBlank start with VCOUNT and DISPSTAT updated, before the edge's IRQs. */
extern void (*events_on_vblank)(unsigned long long frame);

/* the CPU's interrupt mask (CPSR I and F) */
extern unsigned int cpu_cpsr_mask;

#endif
