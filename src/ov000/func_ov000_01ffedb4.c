#include "types.h"

typedef struct { s32 a; s32 b; } P;
typedef struct { P *p[2]; u16 n[2]; u8 c[2]; } T;
extern s32 func_02002cc0(s32, s32);
extern s32 func_02002c84(s32, s32);

s32 func_ov000_01ffedb4(T *t, s32 x, s32 k)
{
    P *e;
    s32 px, py;
    s32 cy;
    s32 i;
    s32 lim;
    u8 *q;
    e = (k == 0) ? t->p[0] : t->p[1];
    lim = t->n[k];
    if (lim != 0 && x > lim) {
        x = func_02002cc0(x, lim);
    }
    cy = 0;
    i = 0;
    q = (u8 *)t + k;
    goto cond;
body:
    k = e->a;
    cy = e->b;
    e++;
    if (k == x) return cy;
    if (k > x) {
        return py + func_02002c84((cy - py) * (x - px), k - px);
    }
    px = k;
    py = cy;
    i++;
cond:
    if (i < q[12]) goto body;
    return cy;
}
