#include "types.h"
typedef struct P P;
typedef struct O O;
struct O { O *prev; O *next; P *p; u32 flags; u32 f10; u32 f14; u8 q[1]; };
struct P { u8 pad0[0x1c]; u32 f1c; u8 pad20[0x34]; s32 (*fn)(O *, u32); u32 mask; };
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void FSi_ReleaseCommand(O *, s32);
extern s32 FSi_ExecuteSyncCommand(O *);
extern void FSi_ExecuteAsyncCommand(O *);
static inline BOOL fa(O *o, u32 m) { switch (((volatile O *)o)->flags & m) { default: return 1; case 0: return 0; } }
static inline BOOL fb(P *p, u32 m) { switch (((volatile P *)p)->f1c & m) { default: return 1; case 0: return 0; } }
s32 FSi_SendCommand(O *o, u32 i) {
    P *p = o->p;
    u32 m;
    u32 irq;
    O *t;
    O *prev;
    O *next;
    O *w;
    BOOL c;
    m = 1 << i;
    o->f10 = i;
    o->f14 = 2;
    o->flags |= 1;
    irq = OS_DisableInterrupts();
    if (p->f1c & 0x80) {
        FSi_ReleaseCommand(o, 3);
        OS_RestoreInterrupts(irq);
        return 0;
    }
    if (m & 0x1fc) o->flags |= 4;
    t = (O *)((u8 *)p + 0x20);
    prev = o->prev;
    next = o->next;
    if (prev != 0) prev->next = next;
    if (next != 0) next->prev = prev;
    w = t->next;
    if (w != 0) {
        do {
            t = w;
            w = w->next;
        } while (w != 0);
    }
    t->next = o;
    o->prev = t;
    o->next = 0;
    c = 0;
    if (p->f1c & 8) c = 1;
    if (c || fb(p, 0x10)) goto locked;
    p->f1c |= 0x10;
    OS_RestoreInterrupts(irq);
    if (p->mask & 0x200) p->fn(o, 9);
    irq = OS_DisableInterrupts();
    o->flags |= 0x40;
    if (!fa(o, 4)) {
        OS_RestoreInterrupts(irq);
        FSi_ExecuteAsyncCommand(o);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    goto done;
locked:
    if (!fa(o, 4)) {
        OS_RestoreInterrupts(irq);
        return 1;
    }
    do {
        OS_SleepThread(o->q);
    } while (!(((volatile O *)o)->flags & 0x40));
    OS_RestoreInterrupts(irq);
done:
    return FSi_ExecuteSyncCommand(o);
}
