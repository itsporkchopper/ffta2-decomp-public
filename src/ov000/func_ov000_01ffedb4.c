#include "types.h"
#pragma opt_loop_invariants off
typedef struct { s32 a; s32 b; } P;
typedef struct { P *p[2]; u16 n[2]; u8 c[2]; } T;
extern s32 func_02002cc0(s32, s32);
extern s32 func_02002c84(s32, s32);

s32 func_ov000_01ffedb4(T *t, s32 x, s32 k)
{
    P *e;
    s32 px;
    s32 py;
    s32 cy;
    s32 i;
    s32 lim;
    s32 v;
    if (k == 0) e = t->p[0]; else e = t->p[1];
    lim = t->n[k];
    if (lim != 0 && x > lim) {
        x = func_02002cc0(x, lim);
    }
    cy = 0;
    i = 0;
    goto cond;
body:
    v = e->a;
    cy = e->b;
    e++;
    if (v == x) return cy;
    if (v > x) {
        return py + func_02002c84((cy - py) * (x - px), v - px);
    }
    px = v;
    py = cy;
    i++;
cond:
    if (i < t->c[k]) goto body;
    return cy;
}
