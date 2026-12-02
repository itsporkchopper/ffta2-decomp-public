/* NitroSDK's OS assembly (src/main/OS_*.s, src/itcm/Interrupt_*.s): the
 * CPSR interrupt mask, the waits (where time moves: port/runtime/events.c),
 * lock IDs, thread contexts and the IRQ dispatcher with its thread-switching
 * return path. Threads: the SDK's scheduler is the game's C and runs
 * unchanged; OS_SaveContext records which native context (port/host/
 * context.h) is the thread's and returns 0, OS_LoadContext switches to it
 * (its OS_SaveContext then "returns 1" by returning out of the switch).
 * After khdays-port port/hal/sdk_thread.c and sdk_irq.c (MIT). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hal.h"
#include "context.h"
#include "events.h"
#include "io.h"
#include "io_math.h"

/* ---- the CPSR's interrupt bits ---- */

u32 OS_DisableInterrupts(void)
{
    u32 old = cpu_cpsr_mask & 0x80;
    cpu_cpsr_mask |= 0x80;
    return old;
}

u32 OS_EnableInterrupts(void)
{
    u32 old = cpu_cpsr_mask & 0x80;
    cpu_cpsr_mask &= ~0x80u;
    events_poll();
    return old;
}

u32 OS_RestoreInterrupts(u32 state)
{
    u32 old = cpu_cpsr_mask & 0x80;
    cpu_cpsr_mask = (cpu_cpsr_mask & ~0x80u) | (state & 0x80);
    events_poll();
    return old;
}

u32 OS_DisableInterrupts_IrqAndFiq(void)
{
    u32 old = cpu_cpsr_mask & 0xc0;
    cpu_cpsr_mask |= 0xc0;
    return old;
}

u32 OS_RestoreInterrupts_IrqAndFiq(u32 state)
{
    u32 old = cpu_cpsr_mask & 0xc0;
    cpu_cpsr_mask = (cpu_cpsr_mask & ~0xc0u) | (state & 0xc0);
    events_poll();
    return old;
}

u32 OS_GetCpsrIrq(void)
{
    return cpu_cpsr_mask & 0x80;
}

/* ---- waits ---- */

void OS_Halt(void)
{
    events_halt();
}

/* SVC 3: about 4 cycles of the 67 MHz CPU per count */
void WaitByLoop(u32 count)
{
    events_spin((unsigned long long)count * 2);
}

/* a loop of `cycles` CPU cycles, 4 a turn */
void OS_SpinWait(u32 cycles)
{
    events_spin(cycles / 2);
}

void OSi_WaitVCount0(void)
{
    u32 ime = khdays_vload32(0x04000208);
    khdays_vstore32(0x04000208, 0);
    events_wait_line0();
    khdays_vstore32(0x04000208, ime);
}

/* ---- lock IDs: a bitmap of free IDs at 0x027fffb0 (0x40-0x5f, 0x60-0x7f) ---- */

u32 OS_GetLockID(void)
{
    khdays_ref w = 0x027fffb0;
    u32 base = 0x40;
    if (rd32(w) == 0) {
        w += 4;
        base = 0x60;
        if (rd32(w) == 0)
            return 0xfffffffdu; /* OS_LOCK_ID_ERROR */
    }
    u32 n = (u32)__builtin_clz(rd32(w));
    wr32(w, rd32(w) & ~(0x80000000u >> n));
    return base + n;
}

void OS_ReleaseLockID(u32 id)
{
    khdays_ref w = 0x027fffb0;
    if (id >= 0x60) {
        w += 4;
        id -= 0x60;
    } else {
        id -= 0x40;
    }
    wr32(w, rd32(w) | (0x80000000u >> id));
}

/* ---- thread contexts (OSContext: cpsr +0, r0-r12 +4, sp +0x38, lr +0x3c,
 * pc + 4 +0x40, the SVC stack +0x44, the maths unit's state +0x48) ---- */

#define THREAD_STACK 0x80000u
#define MAX_THREADS 64

typedef struct {
    khdays_ref ctx;
    Context *native;
} Thread;
static Thread threads[MAX_THREADS];

static Thread *thread_of(khdays_ref ctx, int add)
{
    Thread *empty = 0;
    for (int i = 0; i < MAX_THREADS; i++) {
        if (threads[i].ctx == ctx)
            return &threads[i];
        if (!threads[i].ctx && !empty)
            empty = &threads[i];
    }
    if (!add)
        return 0;
    if (!empty) {
        fprintf(stderr, "os: more than %d thread contexts\n", MAX_THREADS);
        abort();
    }
    empty->ctx = ctx;
    empty->native = 0;
    return empty;
}

/* the maths unit's state per thread (src/main/CP_SaveContext.s and
 * CPi_RestoreContext.s): +0x00 DIV_NUMER and DIV_DENOM, +0x10 SQRT_PARAM,
 * +0x18 DIVCNT & 3, +0x1a SQRTCNT & 1 (0x1c bytes) */
static void cp_save(khdays_ref at)
{
    for (u32 o = 0; o < 0x10; o += 4)
        wr32(at + o, io_math_load(0x04000290 + o, 4));
    wr32(at + 0x10, io_math_load(0x040002b8, 4));
    wr32(at + 0x14, io_math_load(0x040002bc, 4));
    wr16(at + 0x18, (u16)(io_math_load(0x04000280, 2) & 3));
    wr16(at + 0x1a, (u16)(io_math_load(0x040002b0, 2) & 1));
}

static void cp_restore(khdays_ref at)
{
    for (u32 o = 0; o < 0x10; o += 4)
        io_math_store(0x04000290 + o, 4, rd32(at + o));
    io_math_store(0x04000280, 2, rd16(at + 0x18));
    io_math_store(0x040002b0, 2, rd16(at + 0x1a));
    io_math_store(0x040002b8, 4, rd32(at + 0x10));
    io_math_store(0x040002bc, 4, rd32(at + 0x14));
}

static void thread_entry(void *arg)
{
    khdays_ref ctx = (khdays_ref)(unsigned long)arg;
    u32 pc = rd32(ctx + 0x40) - 4;
    u32 r0 = rd32(ctx + 0x04);
    cpu_cpsr_mask = rd32(ctx + 0x00) & 0xc0;
    DS_CALL1(pc, r0);
    /* the thread function returned: to its lr (OS_ExitThread) */
    DS_CALL0(rd32(ctx + 0x3c));
    fprintf(stderr, "os: a thread ran past its exit\n");
    abort();
}

void OS_InitContext(khdays_ref ctx, u32 newpc, u32 newsp)
{
    newpc += 4;
    wr32(ctx + 0x40, newpc);
    wr32(ctx + 0x44, newsp);
    newsp -= 0x40;
    if (newsp & 4)
        newsp -= 4;
    wr32(ctx + 0x38, newsp);
    wr32(ctx + 0x00, (newpc & 1) ? 0x3f : 0x1f);
    for (u32 o = 0x04; o <= 0x34; o += 4)
        wr32(ctx + o, 0);
    wr32(ctx + 0x3c, 0);
    Thread *t = thread_of(ctx, 1);
    if (t->native && t->native != context_current())
        context_delete(t->native);
    t->native = context_create(thread_entry, (void *)(unsigned long)ctx, THREAD_STACK);
}

static int trace_threads = -1;
#define TRACE_T(...) do { if (trace_threads < 0) trace_threads = getenv("FFTA2_TRACE_THREADS") != 0; \
    if (trace_threads) fprintf(stderr, __VA_ARGS__); } while (0)

u32 OS_SaveContext(khdays_ref ctx)
{
    Thread *t = thread_of(ctx, 1);
    TRACE_T("save 0x%08x as native %p (frame %llu, irq %d)\n", ctx, (void *)context_current(), events_frame(),
            events_in_irq());
    t->native = context_current();
    cp_save(ctx + 0x48);
    wr32(ctx + 0x00, 0x1f | (cpu_cpsr_mask & 0xc0));
    return 0;
}

void OS_LoadContext(khdays_ref ctx)
{
    Thread *t = thread_of(ctx, 0);
    if (!t || !t->native) {
        fprintf(stderr, "os: OS_LoadContext of a context never saved or initialised (0x%08x)\n", ctx);
        abort();
    }
    cp_restore(ctx + 0x48);
    cpu_cpsr_mask = rd32(ctx + 0x00) & 0xc0;
    TRACE_T("load 0x%08x: native %p from %p\n", ctx, (void *)t->native, (void *)context_current());
    extern void script_poll(void);
    script_poll();
    context_switch(t->native);
}

/* ---- the IRQ (src/itcm/Interrupt_DispatchPendingHandler.s and
 * Interrupt_ResumeWithThreadScheduling.s) ---- */

#define IRQ_TABLE 0x027e0000u        /* gOsIrqHandlerTable */
#define IRQ_WAIT_QUEUE 0x027e0060u   /* gOsIrqWaitQueue: head, tail */
#define THREAD_INFO 0x0211e9c8u      /* gOsThreadInfo */

void Interrupt_ResumeWithThreadScheduling(void);

void Interrupt_DispatchPendingHandler(void)
{
    if (khdays_vload32(0x04000208) == 0)
        return;
    u32 pending = khdays_vload32(0x04000210) & khdays_vload32(0x04000214);
    if (pending == 0)
        return;
    u32 index = (u32)__builtin_ctz(pending); /* the lowest pending source */
    khdays_vstore32(0x04000214, 1u << index);
    DS_CALL0(rd32(IRQ_TABLE + 4 * index));
    Interrupt_ResumeWithThreadScheduling();
}

void Interrupt_ResumeWithThreadScheduling(void)
{
    u32 t = rd32(IRQ_WAIT_QUEUE);
    if (t) {
        do { /* wake every thread waiting for an IRQ */
            wr32(t + 0x64, 1);
            wr32(t + 0x78, 0);
            wr32(t + 0x7c, 0);
            u32 next = rd32(t + 0x80);
            wr32(t + 0x80, 0);
            t = next;
        } while (t);
        wr32(IRQ_WAIT_QUEUE, 0);
        wr32(IRQ_WAIT_QUEUE + 4, 0);
        wr16(THREAD_INFO + 0, 1);
    }
    if (rd16(THREAD_INFO + 0) == 0)
        return;
    wr16(THREAD_INFO + 0, 0);
    u32 next = rd32(THREAD_INFO + 8);
    while (next && rd16(next + 0x64) != 1)
        next = rd32(next + 0x68);
    if (!next)
        return;
    u32 current = rd32(THREAD_INFO + 4);
    if (next == current)
        return;
    u32 cb = rd32(THREAD_INFO + 0xc);
    if (cb)
        ((void (*)(u32, u32))khdays_function(cb))(current, next);
    wr32(THREAD_INFO + 4, next);
    /* the interrupted thread keeps the CPSR it was interrupted in (IRQs on) */
    OS_SaveContext(current);
    wr32(current, 0x1f);
    events_irq_exit();
    OS_LoadContext(next);
}

/* ---- diagnostics: every thread, its state and where its native context
 * is suspended (the watchdog, port/runtime/main.c) ---- */
void os_dump_threads(void)
{
    const u32 info = THREAD_INFO;
    if (!window_range_accessible(info, 0x0c, 0)) {
        fprintf(stderr, "threads: thread info unavailable at 0x%08x\n", info);
        return;
    }

    fprintf(stderr, "threads: current 0x%08x reschedule %u\n", rd32(info + 4), rd16(info));
    u32 seen[MAX_THREADS];
    unsigned int count = 0;
    for (u32 t = rd32(info + 8); t; t = rd32(t + 0x68)) {
        for (unsigned int i = 0; i < count; i++) {
            if (seen[i] == t) {
                fprintf(stderr, "  thread list repeats 0x%08x\n", t);
                return;
            }
        }
        if (count == MAX_THREADS) {
            fprintf(stderr, "  thread list exceeds %d records at 0x%08x\n", MAX_THREADS, t);
            return;
        }
        if ((t & 3u) || !window_range_accessible(t, 0x7c, 0)) {
            fprintf(stderr, "  thread record unavailable at 0x%08x\n", t);
            return;
        }
        seen[count++] = t;
        fprintf(stderr, "  thread 0x%08x state %u queue 0x%08x prio %u id %u\n", t, rd32(t + 0x64), rd32(t + 0x78),
                rd32(t + 0x70), rd32(t + 0x6c));
        Thread *th = thread_of(t, 0);
        if (!th || !th->native || th->native == context_current())
            continue;
        context_dump_backtrace(th->native);
    }
}

/* ---- reset ---- */

void OS_ResetSystem(u32 parameter)
{
    fprintf(stderr, "os: OS_ResetSystem(0x%x): a reset is not modelled yet\n", parameter);
    exit(7);
}

void Reset_ClearSharedStateAndJumpToEntry(void)
{
    fprintf(stderr, "os: Reset_ClearSharedStateAndJumpToEntry: a reset is not modelled yet\n");
    exit(7);
}
