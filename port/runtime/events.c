/* Time and interrupts (docs/native/design.md "Runtime: Time"). A line is
 * 2130 bus cycles, a frame 263 lines (VBlank from line 192). Time moves
 * only at the game's waits: OS_Halt (the idle thread), the spin waits and
 * the VCOUNT wait; an interrupt is taken there, or when the game unmasks
 * one that is pending (events_poll from the HAL and the IME/IE writes). */
#include "events.h"

#include "io.h"
#include "arm7.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>

unsigned int cpu_cpsr_mask; /* 0x80: IRQ disabled */
unsigned int khdays_spin_count;
void (*events_on_vblank)(unsigned long long frame);

#define HDRAW_CYCLES (48u + 256u * 6u)

static unsigned int line;
static unsigned long long now_cycles; /* bus cycles since boot */

unsigned long long events_now(void)
{
    return now_cycles;
}
static unsigned long long line_cycle; /* cycles into the current line */
static unsigned long long frame;
static int dispatching;

extern void Interrupt_DispatchPendingHandler(void); /* port/hal/os.c */

unsigned long long events_frame(void)
{
    return frame;
}

static int irq_unmasked(void)
{
    return !dispatching && !(cpu_cpsr_mask & 0x80) && (IO32(0x208) & 1);
}

/* an interrupt's return switches threads (Interrupt_ResumeWithThreadScheduling):
 * IRQ mode ends there; the dispatch still on the old thread's stack finishes
 * when that thread is resumed */
void events_irq_exit(void)
{
    dispatching = 0;
}

int events_in_irq(void)
{
    return dispatching;
}

void events_poll(void)
{
    unsigned int serviced = 0;
    while (irq_unmasked()) {
        unsigned int pending = IO32(0x210) & IO32(0x214);
        if (!pending)
            return;
        /* The dispatcher selects the lowest bit. Defer it if it reasserts
         * so an interrupt can keep its priority without trapping this poll. */
        unsigned int source = pending & (0u - pending);
        if (serviced & source)
            return;
        serviced |= source;
        dispatching = 1;
        if (getenv("FFTA2_TRACE_IRQ"))
            fprintf(stderr, "irq IE %08x IF %08x\n", IO32(0x210), IO32(0x214));
        unsigned int saved = cpu_cpsr_mask;
        cpu_cpsr_mask |= 0x80; /* the IRQ mode runs with IRQs masked */
        Interrupt_DispatchPendingHandler();
        cpu_cpsr_mask = saved;
        dispatching = 0;
    }
}

static void next_line(void)
{
    line = (line + 1) % LINES;
    if (line == 0)
        frame++;
    const unsigned int lcd_irqs = io_set_line(line);
    if (line == 192) {
        io_vblank();
        if (events_on_vblank)
            events_on_vblank(frame);
        io_finish_vblank();
    }
    if (lcd_irqs)
        io_raise(lcd_irqs);
}

static unsigned long long next_io_event(void)
{
    unsigned long long card = card_next_due(now_cycles);
    unsigned long long alarm = arm7_next_due(now_cycles);
    return !card || (alarm && alarm < card) ? alarm : card;
}

static unsigned long long cycles_to_event(unsigned int timer_irqs)
{
    unsigned int edge = line_cycle < HDRAW_CYCLES ? HDRAW_CYCLES : LINE_CYCLES;
    unsigned long long step = edge - line_cycle;
    unsigned long long due = next_io_event();
    if (due && due < step)
        step = due;
    unsigned long long timer = io_timers_next(timer_irqs);
    return timer < step ? timer : step;
}

/* Advance to each LCD, I/O or deliverable timer event within the wait. */
static void advance(unsigned long long cycles, int dispatch_irqs)
{
    khdays_spin_count = 0;
    while (cycles) {
        unsigned int timer_irqs = dispatch_irqs && irq_unmasked() ? IO32(0x210) : 0;
        unsigned long long step = cycles_to_event(timer_irqs);
        if (step > cycles)
            step = cycles;
        io_timers_advance(step);
        line_cycle += step;
        now_cycles += step;
        card_tick(now_cycles);
        arm7_tick(now_cycles);
        cycles -= step;
        if (line_cycle == HDRAW_CYCLES) {
            io_hblank();
        } else if (line_cycle == LINE_CYCLES) {
            line_cycle = 0;
            next_line();
        }
        /* The caller handles the final poll, including a zero-cycle wait. */
        if (dispatch_irqs && cycles)
            events_poll();
    }
}

void events_halt(void)
{
    extern void script_poll(void);
    script_poll();
    /* the CPU sleeps until IE & IF (IME and the CPSR only decide whether
     * the interrupt is then taken) */
    while (!(IO32(0x210) & IO32(0x214)))
        advance(cycles_to_event(IO32(0x210)), 0);
    events_poll();
}

/* 1024 volatile reads without a wait: a polling loop (khdays_references.h) */
void khdays_spin_tick(void)
{
    static unsigned int n;
    khdays_spin_count = 0;
    if (getenv("FFTA2_TRACE_SPIN") && n++ % 2000 == 0)
        fprintf(stderr, "spin: IME %u IE %08x IF %08x cpsr mask %02x frame %llu\n", IO32(0x208), IO32(0x210),
                IO32(0x214), cpu_cpsr_mask, frame);
    events_spin(LINE_CYCLES / 4);
}

void events_spin(unsigned long long cycles)
{
    advance(cycles, 1);
    events_poll();
}

void events_wait_line0(void)
{
    if (line == 0 && line_cycle == 0)
        return;
    advance((unsigned long long)(LINES - line) * LINE_CYCLES - line_cycle, 0);
}
