#include "types.h"
extern void Color_Bgr555ToFx32(u32 c, s32 *r, s32 *g, s32 *b);
extern void Color_BlendFx32Channels(s32 *o0, s32 *o1, s32 *o2, s32 f0, s32 f1, s32 f2, s32 t0, s32 t1, s32 t2, s32 t);
void Palette_AddTint(u16 *dst, u16 *src, u32 tint, s32 t, unsigned long n)
{
    s32 tt;
    s32 R0, G0, B0;
    s32 r, g, b;
    s32 a, c, d;
    unsigned long i;
    u32 bv, gv;
    Color_Bgr555ToFx32(tint, &R0, &G0, &B0);
    i = 0;
    tt = t << 12;
    goto cond;
body:
    Color_Bgr555ToFx32(src[i], &r, &g, &b);
    a = r + R0;
    gv = g;
    c = gv + G0;
    bv = b;
    d = bv + B0;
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
    Color_BlendFx32Channels(&r, &g, &b, r, gv, bv, a, c, d, tt);
    dst[i] = (r >> 12) | ((g >> 12) << 5) | ((b >> 12) << 10);
    i++;
cond:
    if (i < n) goto body;
}
