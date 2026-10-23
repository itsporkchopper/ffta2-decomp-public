#include "types.h"
extern u16 func_0205a4e8(s32 v);
extern void func_0205eca8(void *o);
extern void (*const data_02119c98[])(s32, s32, s32, s32 *, s32 *, s32 *);
typedef struct { u8 p[0xe4]; u16 *dst; u16 *src; u16 n; } O;

void func_0205a66c(O *o, s32 col, s32 w, s32 mode)
{
    s32 r;
    s32 r0;
    s32 tr;
    s32 g;
    s32 half;
    s32 c;
    s32 g0;
    s32 b0;
    s32 tg;
    u16 i;
    void (*fn)(s32, s32, s32, s32 *, s32 *, s32 *);
    s32 tb;
    s32 b;
    if (o->dst == 0 || o->src == 0) return;
    half = (s32)o->n >> 1;
    tr = col & 0x1f;
    tg = (col >> 5) & 0x1f;
    tb = (col >> 10) & 0x1f;
    fn = data_02119c98[mode];
    i = 0;
    goto cond;
body:
    c = o->src[i];
    r = c & 0x1f;
    g = (c >> 5) & 0x1f;
    b = (c >> 10) & 0x1f;
    r0 = r; g0 = g; b0 = b;
    fn(tr, tg, tb, &r, &g, &b);
    r = func_0205a4e8(r0 + ((w * (r - r0)) >> 5));
    g = func_0205a4e8(g0 + ((w * (g - g0)) >> 5));
    b = func_0205a4e8(b0 + ((w * (b - b0)) >> 5));
    o->dst[i] = r | (g << 5) | (b << 10);
    i++;
cond:
    if (i < (u16)half) goto body;
    func_0205eca8(o);
}
