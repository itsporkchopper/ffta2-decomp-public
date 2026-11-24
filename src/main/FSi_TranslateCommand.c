#include "types.h"
typedef struct P P;
typedef struct O O;
struct P { u8 pad0[0xc]; u8 q[0x10]; u32 f1c; u8 pad20[0x34]; s32 (*fn)(O *, u32); u32 mask; };
struct O { u8 pad0[8]; P *p; u32 flags; u32 f10; s32 res; };
extern s32 (*gFsDefaultCommandHandlers[])(O *);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void FSi_ReleaseCommand(O *, s32);
static inline BOOL fa(O *o) { switch (o->flags & 4) { default: return 1; case 0: return 0; } }
static inline BOOL fa2(O *o) { return (((volatile O *)o)->flags & 4) != 0; }
static inline BOOL fb(P *p) { switch (p->f1c & 0x200) { default: return 1; case 0: return 0; } }
s32 FSi_TranslateCommand(O *o, u32 i) {
    s32 r;
    P *p = o->p;
    u32 m = 1 << i;
    if (fa(o)) p->f1c |= 0x200;
    else p->f1c |= 0x100;
    if (p->mask & m) {
        r = p->fn(o, i);
        switch (r) {
        case 0: case 1: case 4:
            o->res = r;
            break;
        case 8:
            p->mask &= ~m;
            r = 7;
            break;
        default:
            break;
        }
    } else {
        r = 7;
    }
    if (r == 7) r = gFsDefaultCommandHandlers[i](o);
    if (r == 6) {
        if (fa(o)) {
            u32 irq = OS_DisableInterrupts();
            if (fb(p)) {
                do {
                    OS_SleepThread(p->q);
                } while (fb(p));
            }
            r = o->res;
            OS_RestoreInterrupts(irq);
        }
    } else {
        if (!fa2(o)) {
            p->f1c &= ~0x100;
            FSi_ReleaseCommand(o, r);
        } else {
            p->f1c &= ~0x200;
            o->res = r;
        }
    }
    return r;
}
