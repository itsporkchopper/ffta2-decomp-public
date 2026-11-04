#include "types.h"
#pragma opt_propagation off
extern void func_0204867c(u32 c, s32 *r, s32 *g, s32 *b);
extern void func_0204856c(s32 *o0, s32 *o1, s32 *o2, s32 f0, s32 f1, s32 f2, s32 t0, s32 t1, s32 t2, s32 t);
void func_020486b0(u16 *dst, u16 *src, u32 tint, s32 t, u32 n)
{
    s32 tt;
    s32 R0, G0, B0;
    s32 r, g, b;
    s32 a, c, d;
    unsigned long i;
    {
        u32 t0 = tint;
        tint = n;
        func_0204867c(t0, &R0, &G0, &B0);
    }
    i = 0;
    tt = t << 12;
    goto cond;
body:
    func_0204867c(src[i], &r, &g, &b);
    a = r + R0;
    c = g + G0;
    d = b + B0;
    if (a < 0) {
        a = 0;
    } else if (a > 0x1f000) {
        a = 0x1f000;
    }
    if (c < 0) {
        c = 0;
    } else if (c > 0x1f000) {
        c = 0x1f000;
    }
    if (d < 0) {
        d = 0;
    } else if (d > 0x1f000) {
        d = 0x1f000;
    }
    func_0204856c(&r, &g, &b, r, g, b, a, c, d, tt);
    dst[i] = (r >> 12) | ((g >> 12) << 5) | ((b >> 12) << 10);
    i++;
cond:
    if (i < tint) goto body;
}
