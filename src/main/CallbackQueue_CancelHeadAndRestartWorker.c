#pragma opt_propagation off
#include "types.h"

typedef struct E { void (*fn)(u32); void (*fn2)(u32); u32 arg; u32 id; } E;
typedef struct Q { s32 head; s32 pad; E e[32]; } Q;
typedef struct Hd { u32 h; u32 a, b, c; } Hd;
extern Q gCallbackQueueFirstHeadIndex[];
extern u8 gCallbackQueueFirstWorkerThread[];
extern u8 gCallbackQueueThread0Stack[];
extern void OS_DestroyThread(void *t);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);
extern void CallbackQueue_ThreadMain(s32 i);
extern void OS_CreateThread(void *t, void *fn, u32 arg, void *stk, u32 size, u32 prio);

void CallbackQueue_CancelHeadAndRestartWorker(Hd s0)
{
    u32 x = s0.h;
    u32 qi = (x << 29) >> 30;
    Q *q = &gCallbackQueueFirstHeadIndex[qi];
    E *e = &q->e[(x << 24) >> 27];
    E *ee;
    u32 off;
    s32 h;
    u32 s;
    if ((e->id >> 8) != (x >> 8)) return;
    if (e->fn == 0) return;
    off = qi * 0xc0;
    OS_DestroyThread(gCallbackQueueFirstWorkerThread + off);
    s = OS_DisableInterrupts();
    h = q->head;
    ee = q->e;
    if (ee[h].fn != 0) {
        ee[h].fn = 0;
        q->head = (h + 1) % 32;
    }
    OS_RestoreInterrupts(s);
    OS_CreateThread(gCallbackQueueFirstWorkerThread + off, CallbackQueue_ThreadMain, qi, gCallbackQueueThread0Stack + (qi << 11) + 0x800, 0x800, qi + 0x14);
}
