#include "types.h"
extern u16 func_0205a4e8(s32 v);
extern void func_0205eca8(void *o);
extern void (*const data_02119c98[])(s32, s32, s32, s32 *, s32 *, s32 *);
typedef struct { u8 p[0xe4]; u16 *dst; u16 *src; u16 n; } O;

void func_0205a66c(O *o, s32 col, s32 w, s32 mode)
{
    void (*fn)(s32, s32, s32, s32 *, s32 *, s32 *);
    u16 i;
    s32 tr, tg, tb;
    s32 half;
    if (o->dst == 0 || o->src == 0) return;
    half = (s32)o->n >> 1;
    tr = col & 0x1f;
    tg = (col >> 5) & 0x1f;
    tb = (col >> 10) & 0x1f;
    fn = data_02119c98[mode];
    i = 0;
    goto cond;
body:
    {
        s32 c = o->src[i];
        s32 r = c & 0x1f;
        s32 g = (c >> 5) & 0x1f;
        s32 b = (c >> 10) & 0x1f;
        s32 r0 = r, g0 = g, b0 = b;
        fn(tr, tg, tb, &r, &g, &b);
        r = func_0205a4e8(r0 + ((w * (r - r0)) >> 5));
        g = func_0205a4e8(g0 + ((w * (g - g0)) >> 5));
        b = func_0205a4e8(b0 + ((w * (b - b0)) >> 5));
        o->dst[i] = r | (g << 5) | (b << 10);
        i++;
    }
cond:
    if (i < (u16)half) goto body;
    func_0205eca8(o);
}
