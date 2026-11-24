#include "types.h"
typedef struct P P;
struct P { u8 pad0[0xc]; u8 q[0x10]; u32 f1c; u32 pad20; struct { u8 pad[0x14]; s32 res; } *f24; u8 pad28[0x28]; s32 (*fn)(P *, u32, u32, u32); };
typedef struct { P *p; u32 pos; } X;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
static inline BOOL fb(P *p) { switch (p->f1c & 0x200) { default: return 1; case 0: return 0; } }
s32 FSi_ReadTable(X *x, u32 a, u32 n) {
    P *p = x->p;
    s32 r;
    p->f1c |= 0x200;
    r = p->fn(p, a, x->pos, n);
    switch (r) {
    case 0:
    case 1:
        p->f1c &= ~0x200;
        break;
    case 6: {
        u32 irq = OS_DisableInterrupts();
        if (fb(p)) {
            do {
                OS_SleepThread(p->q);
            } while (fb(p));
        }
        OS_RestoreInterrupts(irq);
        r = p->f24->res;
        break;
    }
    default:
        break;
    }
    x->pos += n;
    return r;
}
