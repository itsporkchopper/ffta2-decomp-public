#include "types.h"
typedef struct Q { struct Q *next, *prev; s32 f8, fc, f10; u8 pad14[0x15]; u8 b29; u8 pad2a[2]; s32 f2c; } Q;
typedef struct { u8 p[0x6ac]; Q *f6ac; u8 p1[8]; Q *f6b8; } G;
extern void func_0201f188(s32);
extern Q *func_020415ec(Q *, Q *);
extern Q *func_02041624(Q *, u32);
extern u32 func_020a18a4(s32, s32 *);
void func_020ee5f0(G *g, Q *q)
{
    Q *r;
    func_0201f188(q->f10);
    q->f10 = 0;
    if (q->fc >= 2 && g->f6b8 != 0) {
        r = func_02041624(g->f6b8, q->b29);
        if (r != 0) {
            r->f8 = r->f8 - 1;
            if (r->f8 <= 0) {
                g->f6b8 = func_020415ec(g->f6b8, r);
                r->f8 = 0;
                func_020a18a4(8, &r->f10);
            }
        }
    }
    g->f6ac = func_020415ec(g->f6ac, q);
    if (q->f2c == -1) return;
    func_020a18a4(9, &q->f2c);
}
