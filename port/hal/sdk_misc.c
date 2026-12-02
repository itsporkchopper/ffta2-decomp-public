/* The rest of the SDK's hand-written assembly the game calls: cache
 * maintenance (no native effect), the geometry FIFO senders, CP15/CPSR
 * queries and protection-region setters, clz, MATH_QSort and the RTC busy
 * wait, translated from src/main/<name>.s. Every pointer is a DS address
 * (khdays_ref). Each returns the word the asm leaves in r0 (a void
 * caller's caller may read it). */
#include <stdio.h>
#include <stdlib.h>

#include "hal.h"
#include "hal_arm.h"

/* ---- cache maintenance: mcr p15 c7 loops; r0 as the loops leave it ---- */

/* the *Range loops: from addr & ~31 in 32-byte lines while < addr + size */
static u32 cache_lines(khdays_ref addr, u32 size)
{
    khdays_ref end = size + addr;
    addr &= ~0x1fu;
    do
        addr += 0x20;
    while ((s32)addr < (s32)end);
    return addr;
}

u32 DC_FlushAll(void) { return 0x400; }              /* src/main/DC_FlushAll.s */
u32 DC_StoreAll(void) { return 0x400; }              /* src/main/DC_StoreAll.s */
u32 DC_InvalidateAll(void) { return 0; }             /* src/main/DC_InvalidateAll.s */
u32 DC_WaitWriteBufferEmpty(void) { return 0; }      /* src/main/DC_WaitWriteBufferEmpty.s */
u32 IC_InvalidateAll(void) { return 0; }             /* src/main/IC_InvalidateAll.s */
u32 DC_FlushRange(khdays_ref a, u32 n) { return cache_lines(a, n); }      /* src/main/DC_FlushRange.s */
u32 DC_StoreRange(khdays_ref a, u32 n) { return cache_lines(a, n); }      /* src/main/DC_StoreRange.s */
u32 DC_InvalidateRange(khdays_ref a, u32 n) { return cache_lines(a, n); } /* src/main/DC_InvalidateRange.s */
u32 IC_InvalidateRange(khdays_ref a, u32 n) { return cache_lines(a, n); } /* src/main/IC_InvalidateRange.s */

/* ---- geometry FIFO ---- */

/* src/main/GX_SendFifo48B.s and GX_SendFifo64B.s store with stmia r1
 * without write-back: each group goes to r1, r1 + 4, ... (the FIFO port is
 * mirrored over 0x04000400-0x0400043f), and r1 is a register their C
 * callers do not pass: every caller (G3_LoadMtx43 0x02004bc8, G3_MultMtx43
 * 0x02004c00, G3_LoadMtx44 0x02004bac, G3_MultMtx44 0x02004be4) tail-calls
 * with r1 = 0x04000400 (GXFIFO) left from its command write, and the
 * rewritten callers pass the source only, so that is the destination here. */
#define GXFIFO 0x04000400u

/* 4 x (ldmia r0!, 3 words; stmia r1, 3 words) */
u32 GX_SendFifo48B(khdays_ref src)
{
    for (int g = 0; g < 4; g++) {
        u32 w[3];
        for (int i = 0; i < 3; i++)
            w[i] = rd32(src + 4 * i);
        src += 12;
        for (int i = 0; i < 3; i++)
            khdays_vstore32(GXFIFO + 4 * i, w[i]);
    }
    return src;
}

/* 2 x (ldmia r0!, 8 words; stmia r1, 8 words) */
u32 GX_SendFifo64B(khdays_ref src)
{
    for (int g = 0; g < 2; g++) {
        u32 w[8];
        for (int i = 0; i < 8; i++)
            w[i] = rd32(src + 4 * i);
        src += 32;
        for (int i = 0; i < 8; i++)
            khdays_vstore32(GXFIFO + 4 * i, w[i]);
    }
    return src;
}

/* src/main/GXi_NopClearFifo128_.s: 32 x stmia r0 of four zero words (to
 * r0 .. r0 + 0xc each time); its one caller, G3X_ClearFifo, passes
 * 0x04000400 */
u32 GXi_NopClearFifo128_(khdays_ref fifo)
{
    for (int g = 0; g < 32; g++)
        for (int i = 0; i < 4; i++)
            khdays_vstore32(fifo + 4 * i, 0);
    return fifo;
}

/* ---- CPU state ---- */

/* src/main/OsCountZeroBits.s: clz (32 for 0) */
u32 OsCountZeroBits(u32 v) { return arm_clz(v); }

/* src/main/OS_GetDTCMAddress.s: CP15 c9,c1,0 & 0xfffff000; the DTCM is at
 * 0x027e0000 (port/runtime/window.h DTCM) */
u32 OS_GetDTCMAddress(void) { return DTCM; }

/* src/main/OS_GetProcMode.s: cpsr & 0x1f: IRQ mode (0x12) while an
 * interrupt is dispatched (the SDK then defers a reschedule to the IRQ's
 * return, OSi_RescheduleThread), else system mode */
#include "events.h"
u32 OS_GetProcMode(void) { return events_in_irq() ? 0x12 : 0x1f; }

/* src/main/OS_SetProtectionRegion1.s, OS_SetProtectionRegion2.s: mcr p15
 * c6 only (no memory written); r0 unchanged */
u32 OS_SetProtectionRegion1(u32 v) { return v; }
u32 OS_SetProtectionRegion2(u32 v) { return v; }

/* src/main/OS_SetDPermissionsForProtectionRegion.s: CP15 c5 read-modify-
 * write only; r0 unchanged */
u32 OS_SetDPermissionsForProtectionRegion(u32 clear, u32 set)
{
    (void)set;
    return clear;
}

/* src/main/OS_UnlockCartridgeAlias.s: a tail call (bx) to
 * OS_UnlockCartridge with r0 as given, not a no-op */
extern s32 OS_UnlockCartridge(u32 lockId);
u32 OS_UnlockCartridgeAlias(u32 lockId) { return (u32)OS_UnlockCartridge(lockId); }

/* src/main/RtcWaitBusy.s spins while gRtcRequestLockWaitBase (0x02120a78)
 * is 1, until the ARM7's RTC reply (its IRQ handler) clears it: a wait
 * point, time passing a line at a time so the reply's interrupt is taken.
 * Returns the asm's r0 on exit (the word, no longer 1). */
#include "events.h"
#define RTC_LOCK_WAIT 0x02120a78u
u32 RtcWaitBusy(void)
{
    u32 v;
    while ((v = khdays_vload32(RTC_LOCK_WAIT)) == 1)
        events_spin(LINE_CYCLES);
    return v;
}

/* ---- MATH_QSort ---- */

/* src/main/MATH_QSort.s: an explicit-stack quicksort of n elements of
 * width bytes at base, cmp(a, b) a game function reference returning
 * <0/0/>0 for element addresses a and b. work holds the stack of (lo, hi)
 * element-address pairs; 0 makes the asm carve (32 - clz(n)) pairs from its
 * own stack, invisible after return, so natively a host array then. With a
 * work buffer the pushes are DS memory writes, made here as there.
 * Elements swap byte by byte if width & 3, else word by word; each swap
 * writes the second element's unit before the first's (swp, then str).
 * Comparisons of element addresses are signed, as the asm's. Returns the
 * asm's r0: base if n <= 1, else the frame size + 4 with no work buffer,
 * else the last comparison result or swap count (0). */
typedef s32 (*qsort_cmp)(khdays_ref, khdays_ref);

typedef struct {
    khdays_ref work;  /* 0: host stack */
    u32 host[2 * 64];
    u32 depth;        /* words pushed */
} QStack;

static void qpush(QStack *q, u32 v)
{
    if (q->work)
        wr32(q->work + 4 * q->depth, v);
    else if (q->depth < sizeof q->host / sizeof q->host[0])
        q->host[q->depth] = v;
    else {
        fprintf(stderr, "MATH_QSort: work stack overflow\n");
        abort();
    }
    q->depth++;
}

static u32 qpop(QStack *q)
{
    q->depth--;
    return q->work ? rd32(q->work + 4 * q->depth) : q->host[q->depth];
}

/* swap width bytes: the unit of b written first, then a's (returns the
 * final countdown, 0) */
static u32 qswap(khdays_ref a, khdays_ref b, u32 width)
{
    u32 n = width;
    if (width & 3) {
        do {
            u32 va = rd8(a);
            n--;
            u32 vb = rd8(b);
            wr8(b, va);
            b++;
            wr8(a, vb);
            a++;
        } while (n != 0);
    } else {
        do {
            u32 va = rd32(a);
            n -= 4;
            u32 vb = rd32(b);
            wr32(b, va);
            b += 4;
            wr32(a, vb);
            a += 4;
        } while (n != 0);
    }
    return n;
}

u32 MATH_QSort(khdays_ref base, u32 n, u32 width, khdays_ref cmp_ref, khdays_ref work)
{
    QStack stack, *q = &stack;
    if ((s32)n <= 1)
        return base;
    qsort_cmp cmp = (qsort_cmp)khdays_function(cmp_ref);
    u32 frame = work ? 0 : (32 - arm_clz(n)) << 3;
    u32 r0 = 0;
    q->work = work;
    q->depth = 0;
    qpush(q, base);
    qpush(q, (n - 1) * width + base);
    u32 shift = 32 - arm_clz(width);
    while (q->depth != 0) {
        khdays_ref hi = qpop(q);
        khdays_ref lo = qpop(q);
        if (hi - lo == width) {
            r0 = (u32)cmp(lo, hi);
            if ((s32)r0 > 0)
                r0 = qswap(lo, hi, width);
            continue;
        }
        /* the pivot: element (hi - lo) >> shift, swapped to lo */
        khdays_ref mid = arm_lsr(hi - lo, shift) * width + lo;
        qswap(mid, lo, width);
        khdays_ref i = lo + width, j = hi;
        for (;;) {
            while ((s32)i < (s32)hi && (s32)cmp(i, lo) < 0)
                i += width;
            while ((s32)cmp(j, lo) > 0)
                j -= width;
            if ((s32)i >= (s32)j)
                break;
            qswap(i, j, width);
            i += width;
            j -= width;
            if (!((s32)i <= (s32)j))
                break;
        }
        r0 = qswap(lo, j, width);
        if ((s32)(j - lo) > (s32)(hi - j)) {
            if ((s32)lo < (s32)(j - width)) {
                qpush(q, lo);
                qpush(q, j - width);
            }
            if ((s32)(j + width) < (s32)hi) {
                qpush(q, j + width);
                qpush(q, hi);
            }
        } else {
            if ((s32)(j + width) < (s32)hi) {
                qpush(q, j + width);
                qpush(q, hi);
            }
            if ((s32)lo < (s32)(j - width)) {
                qpush(q, lo);
                qpush(q, j - width);
            }
        }
    }
    return work ? r0 : frame + 4;
}
