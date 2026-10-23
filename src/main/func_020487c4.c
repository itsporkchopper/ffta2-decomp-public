#include "types.h"
extern void func_0204867c(u32 c, s32 *r, s32 *g, s32 *b);
extern void func_0204856c(s32 *o0, s32 *o1, s32 *o2, s32 f0, s32 f1, s32 f2, s32 t0, s32 t1, s32 t2, s32 t);
extern s32 func_02002b60(s32 a, s32 b);
extern u32 func_02048134(u32 c);
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void func_020487c4(u16 *dst, u16 *src, u32 tint, s32 t, u32 n)
{
    s32 R0, G0, B0;
    s32 r, g, b;
    s32 a, c, d;
    u32 i;
    s32 tt;
    s32 gray;
    func_0204867c(tint, &R0, &G0, &B0);
    tt = t << 12;
    i = 0;
    goto cond;
body:
    gray = func_02048134(src[i]) << 12;
    func_0204867c(src[i], &r, &g, &b);
    a = func_02002b60(fxm(R0, gray), 0x1f000);
    c = func_02002b60(fxm(G0, gray), 0x1f000);
    d = func_02002b60(fxm(B0, gray), 0x1f000);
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
    if (i < n) goto body;
}
