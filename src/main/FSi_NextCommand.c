#include "types.h"
typedef struct P P;
typedef struct O O;
struct O { u8 pad0[4]; O *next; P *p; u32 flags; u8 pad10[8]; u8 q[0x30]; };
struct P { u8 pad0[0x14]; u8 q14[8]; u32 f1c; u8 pad20[4]; O *head; u8 pad28[0x2c]; s32 (*fn)(O *, u32); u32 mask; };
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void FS_InitFile(O *);
extern void FSi_ReleaseCommand(O *, s32);
static inline BOOL f1(P *p, u32 m) { switch (((volatile P *)p)->f1c & m) { default: return 1; case 0: return 0; } }
static inline BOOL f2(O *o, u32 m) { switch (((volatile O *)o)->flags & m) { default: return 1; case 0: return 0; } }
O *FSi_NextCommand(P *p) {
    u32 irq;
    O *o;
    O *n;
    irq = OS_DisableInterrupts();
    if (f1(p, 0x20)) {
        p->f1c &= ~0x20;
        o = p->head;
        if (o != 0) {
            do {
                n = o->next;
                if (f2(o, 2)) {
                    if (p->head == o) p->head = n;
                    FSi_ReleaseCommand(o, 3);
                    if (n == 0) n = p->head;
                }
                o = n;
            } while (n != 0);
        }
    }
    if (!f1(p, 0x40) && !f1(p, 8) && (n = p->head) != 0) {
        BOOL c = !f1(p, 0x10);
        if (c) p->f1c |= 0x10;
        OS_RestoreInterrupts(irq);
        if (c && (p->mask & 0x200)) p->fn(n, 9);
        irq = OS_DisableInterrupts();
        n->flags |= 0x40;
        if (f2(n, 4)) {
            OS_WakeupThread(n->q);
            OS_RestoreInterrupts(irq);
            return 0;
        }
        OS_RestoreInterrupts(irq);
        return n;
    }
    if (f1(p, 0x10)) {
        p->f1c &= ~0x10;
        if (p->mask & 0x400) {
            O l;
            FS_InitFile(&l);
            l.p = p;
            p->fn(&l, 10);
        }
    }
    if (f1(p, 0x40)) {
        p->f1c = (p->f1c & ~0x40) | 8;
        OS_WakeupThread(p->q14);
    }
    OS_RestoreInterrupts(irq);
    return 0;
}
