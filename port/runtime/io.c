/* The ARM9's I/O registers, as the rewritten game reaches them
 * (khdays_io_load/store). Most registers are storage the display and the
 * runtime read; these act: IME/IE/IF (IF written one-to-clear), DISPSTAT
 * and VCOUNT, the four timers, the four DMA channels (immediate, VBlank,
 * HBlank, card and geometry-FIFO starts), the maths unit (io_math.c), the card
 * (ROMCTRL, command, data at 0x04100010: card.c), the IPC sync and FIFO to
 * the ARM7 (arm7.c), KEYINPUT. Behaviour per GBATEK. */
#include "io.h"
#include "battle_wide.h"
#include "vram.h"
#include "gpu2d.h"
#include "gpu3d.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arm7.h"
#include "card.h"
#include "io_math.h"
#include "window.h"
#include "events.h"

unsigned char io_regs[IO_SIZE];

static unsigned int keys = 0; /* active high */
static unsigned int line;

/* IPC: the receive FIFO (ARM7 to ARM9) */
#define FIFO_DEPTH 16
static unsigned int recv_fifo[FIFO_DEPTH];
static int recv_head, recv_count;
static unsigned int recv_last;

/* timers */
static struct {
    unsigned short reload;
    unsigned long long counter; /* current 16-bit count */
    unsigned long long sub;     /* bus cycles not yet counted */
} timers[4];

static const unsigned int prescale_shifts[4] = {0, 6, 8, 10};

void io_raise(unsigned int irq)
{
    IO32(0x214) |= irq;
}

void io_reset(void)
{
    memset(io_regs, 0, sizeof io_regs);
    memset(timers, 0, sizeof timers);
    recv_head = recv_count = 0;
    IO16(0x130) = 0x3ff;
    IO16(0x184) = 0x0101; /* both FIFOs empty */
    IO16(0x300) = 1;      /* POSTFLG: past the boot (the firmware sets it; CTRDG checks it) */
    gpu3d_reset();
}

static unsigned int fifo_cnt(void)
{
    unsigned int c = IO16(0x184) & ~0x0303u;
    c |= 1;                          /* send FIFO empty: the ARM7 takes words at once */
    c |= recv_count == 0 ? 0x100 : 0; /* receive FIFO empty */
    c |= recv_count == FIFO_DEPTH ? 0x200 : 0;
    return c;
}

void io_ipc_push(unsigned int word)
{
    if (recv_count == FIFO_DEPTH) {
        fprintf(stderr, "io: the ARM7's replies overflow the receive FIFO\n");
        abort();
    }
    recv_fifo[(recv_head + recv_count) % FIFO_DEPTH] = word;
    recv_count++;
    if (IO16(0x184) & 0x400) /* receive-not-empty IRQ enabled */
        io_raise(IRQ_IPC_RECV);
}

void io_ipc_set_sync(unsigned int value)
{
    IO16(0x180) = (IO16(0x180) & ~0xfu) | (value & 0xf);
}

void io_set_keys(unsigned int k)
{
    keys = k;
}

unsigned int io_set_line(unsigned int l)
{
    line = l;
    unsigned int irq = 0;
    unsigned int stat = IO16(0x004);
    unsigned int vmatch = (stat >> 8) | ((stat & 0x80) << 1);
    stat &= ~7u;
    if (l >= 192 && l < 262)
        stat |= 1;
    if (l == vmatch) {
        stat |= 4;
        if (stat & 0x20)
            irq |= IRQ_VCOUNT;
    }
    IO16(0x004) = stat;
    if (l == 192 && (stat & 0x08))
        irq |= IRQ_VBLANK;
    return irq;
}

/* DMA: channel n's registers at 0xb0 + 12n (SAD, DAD, CNT). A channel
 * starts only when its enable bit goes from 0 to 1: the SDK's MI_StopDma
 * first rewrites CNT with enable still set and the timing cleared to
 * immediate, which must not run the channel again. */
static unsigned int dma_on; /* bit n: channel n enabled */

static void dma_run(int n)
{
    unsigned int base = 0xb0 + 12 * n;
    unsigned int sad = IO32(base), dad = IO32(base + 4), cnt = IO32(base + 8);
    if (getenv("FFTA2_TRACE_CARD") && ((cnt >> 27) & 7) == 5)
        fprintf(stderr, "dma %d (card): 0x%08x -> 0x%08x cnt 0x%08x\n", n, sad, dad, cnt);
    unsigned int words = cnt & 0x1fffff, size = (cnt & (1u << 26)) ? 4 : 2;
    int dmode = (cnt >> 21) & 3, smode = (cnt >> 23) & 3;
    if (words == 0)
        words = 0x200000;
    int wide_geometry = dad == 0x04000400 && battle_wide_active();
    BattleGeometry previous = BATTLE_HUD;
    if (wide_geometry)
        previous = battle_wide_dma_begin(sad);
    for (unsigned int i = 0; i < words; i++) {
        unsigned int v = size == 4 ? khdays_bus_load32(sad) : khdays_bus_load16(sad);
        if (size == 4)
            khdays_vstore32(dad, v);
        else
            khdays_vstore16(dad, v);
        if (dmode == 0 || dmode == 3) dad += size; else if (dmode == 1) dad -= size;
        if (smode == 0) sad += size; else if (smode == 1) sad -= size;
    }
    if (wide_geometry)
        battle_wide_set_scope(previous);
    IO32(base) = sad;
    if (dmode != 3)
        IO32(base + 4) = dad;
    if (!(cnt & (1u << 25)) || ((cnt >> 27) & 7) == 0) { /* not repeating */
        IO32(base + 8) = cnt & ~0x80000000u;
        dma_on &= ~(1u << n);
    }
    if (cnt & (1u << 30))
        io_raise(IRQ_DMA0 << n);
}

static void dma_written(int n)
{
    unsigned int cnt = IO32(0xb8 + 12 * n);
    unsigned int mode = (cnt >> 27) & 7;
    if (!(cnt & 0x80000000u) || mode != 5)
        card_dma_disarm(n);
    if (!(cnt & 0x80000000u)) {
        dma_on &= ~(1u << n);
        return;
    }
    if (dma_on & (1u << n))
        return; /* already running: a rewrite does not restart it */
    dma_on |= 1u << n;
    switch (mode) {
    case 0: dma_run(n); break;          /* immediate */
    case 1: case 2: break;              /* at VBlank or HBlank */
    case 5: card_dma_armed(n); break;    /* when the card has data (card.c) */
    case 7: dma_run(n); break;           /* geometry FIFO: the FIFO takes everything at once */
    default:
        fprintf(stderr, "io: DMA %d start mode %u not modelled\n", n, mode);
        abort();
    }
}

static void dma_trigger(unsigned int timing)
{
    for (int n = 0; n < 4; n++) {
        unsigned int cnt = IO32(0xb8 + 12 * n);
        if ((cnt & 0x80000000u) && ((cnt >> 27) & 7) == timing)
            dma_run(n);
    }
}

void io_vblank(void)
{
    dma_trigger(1);
}

void io_finish_vblank(void)
{
    gpu2d_vblank();
    gpu3d_vblank(); /* a swapped list is drawn for the next frame */
}

void io_hblank(void)
{
    IO16(0x004) |= 2;
    if (line < 192) {
        gpu2d_line((int)line);
        dma_trigger(2);
    }
    if (IO16(0x004) & 0x10)
        io_raise(IRQ_HBLANK);
}

/* a channel armed for the card runs a burst per word the card has ready:
 * the SDK arms it with a count of one word, repeating, so it runs until the
 * block is out (or the channel is stopped) */
void card_dma_run(int n)
{
    const unsigned int control = 0xb8 + 12 * n;
    const unsigned int start_mask = 0x80000000u | (7u << 27);
    const unsigned int card_start = 0x80000000u | (5u << 27);
    while (card_words_left() && (IO32(control) & start_mask) == card_start)
        dma_run(n);
}

/* timers */
static int timer_on(int n) { return IO16(0x102 + 4 * n) & 0x80; }

void io_timers_advance(unsigned long long cycles)
{
    /* A full-width step plus retained prescaler cycles can exceed 64 bits. */
    unsigned __int128 carry = 0;
    unsigned int irqs = 0;
    for (int n = 0; n < 4; n++) {
        unsigned int ctl = IO16(0x102 + 4 * n);
        if (!(ctl & 0x80)) {
            carry = 0;
            continue;
        }
        unsigned __int128 ticks = carry; /* count-up: the previous timer's overflows */
        if (!n || !(ctl & 4)) {
            unsigned int shift = prescale_shifts[ctl & 3];
            unsigned int mask = (1u << shift) - 1;
            unsigned long long phase = (cycles & mask) + timers[n].sub;
            ticks = (unsigned __int128)(cycles >> shift) + (phase >> shift);
            timers[n].sub = phase & mask;
        }
        unsigned int ticks_to_overflow = 0x10000 - timers[n].counter;
        if (ticks < ticks_to_overflow) {
            timers[n].counter += (unsigned int)ticks;
            carry = 0;
            continue;
        }

        unsigned int period = 0x10000 - timers[n].reload;
        unsigned __int128 since_first_overflow = ticks - ticks_to_overflow;
        carry = 1 + since_first_overflow / period;
        timers[n].counter = timers[n].reload + since_first_overflow % period;
        if (ctl & 0x40)
            irqs |= IRQ_TIMER0 << n;
    }
    if (irqs)
        io_raise(irqs);
}

unsigned long long io_timers_next(unsigned int irq_mask)
{
    unsigned long long best = ~0ull;
    if (!(irq_mask & (15u * IRQ_TIMER0)))
        return best;
    /* Four 16-bit stages and a prescaler can exceed the 64-bit clock. */
    __int128 first = 0, period = 0;
    for (int n = 0; n < 4; n++) {
        unsigned int ctl = IO16(0x102 + 4 * n);
        if (!(ctl & 0x80)) {
            period = 0;
            continue;
        }
        unsigned long long remaining_ticks = 0x10000 - timers[n].counter;
        unsigned int reload_ticks = 0x10000 - timers[n].reload;
        if (n > 0 && (ctl & 4)) {
            if (!period)
                continue;
            /* The first tick arrives on the parent's first overflow. */
            first += (remaining_ticks - 1) * period;
            period *= reload_ticks;
        } else {
            unsigned int cycles_per_tick = 1u << prescale_shifts[ctl & 3];
            first = (__int128)remaining_ticks * cycles_per_tick - timers[n].sub;
            period = reload_ticks * cycles_per_tick;
        }
        if ((ctl & 0x40) && (irq_mask & (IRQ_TIMER0 << n)) && first < best)
            best = first > 0 ? (unsigned long long)first : 1;
    }
    return best;
}

static unsigned int read_reg(khdays_ref a, unsigned int size)
{
    unsigned int o = a - 0x04000000u, v = 0;
    if (a == 0x04100000u) { /* IPCFIFORECV */
        if (recv_count) {
            recv_last = recv_fifo[recv_head];
            recv_head = (recv_head + 1) % FIFO_DEPTH;
            recv_count--;
        }
        return recv_last;
    }
    if (a >= 0x04100010u && a < 0x04100014u)
        return card_read_data();
    if (o >= 0x600 && o < 0x6a4) { /* the geometry engine's status and results */
        unsigned int w;
        if (gpu3d_read(o & ~3u, &w))
            return (w >> ((o & 3) * 8)) & (size == 4 ? 0xffffffffu : (1u << (size * 8)) - 1);
    }
    if (o >= IO_SIZE) {
        fprintf(stderr, "io: read of %u bytes at 0x%08x\n", size, a);
        return 0;
    }
    if (o >= 0x100 && o < 0x110 && (o & 3) == 0) /* TMxCNT_L: the counter */
        IO16(o) = (unsigned short)timers[(o - 0x100) >> 2].counter;
    if (o == 0x006 || (o == 0x004 && size == 4))
        IO16(0x006) = (unsigned short)line;
    if (o == 0x130)
        IO16(0x130) = (unsigned short)(~keys & 0x3ff);
    if (o == 0x184 || (o == 0x180 && size == 4))
        IO16(0x184) = (unsigned short)fifo_cnt();
    if (o == 0x1a4)
        IO32(0x1a4) = card_romctrl(IO32(0x1a4));
    if (o == 0x600) /* GXSTAT: FIFO empty and under half, nothing busy */
        IO32(0x600) = (IO32(0x600) & 0xc0000000u) | 0x06000000u;
    memcpy(&v, io_regs + o, size);
    return v;
}

unsigned int khdays_io_load(khdays_ref a, unsigned int size)
{
    if (io_math_owns(a))
        return io_math_load(a, size);
    return read_reg(a, size);
}

void khdays_io_store(khdays_ref a, unsigned int size, unsigned int value)
{
    unsigned int o = a - 0x04000000u;
    if (io_math_owns(a)) {
        io_math_store(a, size, value);
        return;
    }
    if (o >= IO_SIZE) {
        if (a == 0x04100010u) /* card data out: unused by the game */
            return;
        fprintf(stderr, "io: write of %u bytes at 0x%08x = 0x%x\n", size, a, value);
        return;
    }
    if (o == 0x214 || (o > 0x214 && o < 0x218)) { /* IF: write one to clear */
        unsigned int mask = 0;
        memcpy((unsigned char *)&mask + (o - 0x214), &value, size);
        IO32(0x214) &= ~mask;
        return;
    }
    if (o == 0x004) { /* DISPSTAT: status bits are read-only */
        unsigned int keep = IO16(0x004) & 7;
        IO16(0x004) = (unsigned short)((value & ~7u) | keep);
        if (size == 4)
            IO16(0x006) = (unsigned short)line;
        return;
    }
    if (o == 0x006)
        return;
    if (o >= 0x100 && o < 0x110) { /* timers: CNT_L writes the reload */
        for (unsigned int i = 0; i < size; i += 2) {
            unsigned int r = o + i, half = (value >> (8 * i)) & 0xffff;
            int n = (r - 0x100) >> 2;
            if ((r & 3) == 0) {
                timers[n].reload = (unsigned short)half;
            } else {
                int was = timer_on(n);
                IO16(r) = (unsigned short)half;
                if (!was && timer_on(n)) {
                    timers[n].counter = timers[n].reload;
                    timers[n].sub = 0;
                }
            }
        }
        return;
    }
    memcpy(io_regs + o, &value, size);
    unsigned int display_offset = o & 0xfff;
    if (line < 192 && display_offset < 0x40 && display_offset + size > 0x28)
        gpu2d_reference_written(o, size);
    if (o >= 0x208 && o < 0x214) /* IME, IE: an interrupt now unmasked is taken */
        events_poll();
    if (o >= 0xb8 && o < 0xe0 && ((o - 0xb0) % 12) >= 8) /* DMAxCNT */
        dma_written((o - 0xb0) / 12);
    else if (o + size > 0xb8 && o < 0xe0 && size == 4 && ((o + 2 - 0xb0) % 12) == 8)
        dma_written((o - 0xb0) / 12);
    if (o >= 0x400 && o < 0x440) /* GXFIFO */
        gpu3d_fifo(value);
    else if (o >= 0x440 && o < 0x600) /* the geometry command ports */
        gpu3d_port(o - 0x440, value);
    if (o < 0x24a && o + size > 0x240 && !(o == 0x247 && size == 1)) /* VRAMCNT_A-I (0x247 is WRAMCNT) */
        vram_control_written();
    if (o == 0x180 || (o < 0x180 && o + size > 0x180)) /* IPCSYNC out */
        arm7_sync_written((IO16(0x180) >> 8) & 0xf, IO16(0x180) & 0x2000);
    if (o == 0x184) { /* IPCFIFOCNT: bit 3 flushes the send FIFO, bit 14 acknowledges an error */
        if (value & 0x4000)
            IO16(0x184) &= ~0x4000;
        if ((IO16(0x184) & 0x400) && recv_count)
            io_raise(IRQ_IPC_RECV);
    }
    if (o == 0x188) /* IPCFIFOSEND */
        arm7_receive(value);
    if (o == 0x1a4 || (o == 0x1a0 && size == 4) || (o >= 0x1a0 && o < 0x1a8 && o + size > 0x1a4))
        card_romctrl_written(IO32(0x1a4), io_regs + 0x1a8);
}
