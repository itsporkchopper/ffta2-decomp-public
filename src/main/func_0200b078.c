#include "types.h"
typedef struct P P;
struct P { u8 pad0[0xc]; u8 q[0x10]; u32 f1c; u32 pad20; struct { u8 pad[0x14]; s32 res; } *f24; u8 pad28[0x28]; s32 (*fn)(P *, u32, u32, u32); };
typedef struct { P *p; u32 pos; } X;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020072d4(void *);
static inline BOOL fb(P *p) { switch (p->f1c & 0x200) { default: return 1; case 0: return 0; } }
s32 func_0200b078(X *x, u32 a, u32 n) {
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
        u32 irq = func_02008b2c();
        if (fb(p)) {
            do {
                func_020072d4(p->q);
            } while (fb(p));
        }
        func_02008b40(irq);
        r = p->f24->res;
        break;
    }
    default:
        break;
    }
    x->pos += n;
    return r;
}
