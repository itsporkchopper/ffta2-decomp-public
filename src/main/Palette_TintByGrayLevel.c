#include "types.h"
extern void Color_Bgr555ToFx32(u32 c, s32 *r, s32 *g, s32 *b);
extern void Color_BlendFx32Channels(s32 *o0, s32 *o1, s32 *o2, s32 f0, s32 f1, s32 f2, s32 t0, s32 t1, s32 t2, s32 t);
extern s32 FX_Div(s32 a, s32 b);
extern u32 Color_GetWeightedGrayLevel(u32 c);
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void Palette_TintByGrayLevel(u16 *dst, u16 *src, u32 tint, s32 t, u32 n)
{
    s32 R0, G0, B0;
    s32 r, g, b;
    s32 a, c, d;
    u32 i;
    s32 tt;
    s32 gray;
    Color_Bgr555ToFx32(tint, &R0, &G0, &B0);
    tt = t << 12;
    i = 0;
    goto cond;
body:
    gray = Color_GetWeightedGrayLevel(src[i]) << 12;
    Color_Bgr555ToFx32(src[i], &r, &g, &b);
    a = FX_Div(fxm(R0, gray), 0x1f000);
    c = FX_Div(fxm(G0, gray), 0x1f000);
    d = FX_Div(fxm(B0, gray), 0x1f000);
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
    Color_BlendFx32Channels(&r, &g, &b, r, g, b, a, c, d, tt);
    dst[i] = (r >> 12) | ((g >> 12) << 5) | ((b >> 12) << 10);
    i++;
cond:
    if (i < n) goto body;
}
