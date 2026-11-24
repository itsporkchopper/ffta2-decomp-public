#include "types.h"
#pragma opt_propagation off
extern void Color_Bgr555ToFx32(u32 c, s32 *r, s32 *g, s32 *b);
extern s32 FX_Div(s32 a, s32 b);
extern s32 Color_GetGrayLevel(u32 c);
extern s32 func_0204925c();
extern s16 data_02114774[];
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
u16 Color_PulseTint(u32 c, u32 x)
{
    s32 r1, g1, b1;
    s32 r0;
    s32 f;
    s32 r;
    s32 b;
    u32 w;
    u16 h;
    s32 g;
    s32 q;
    s32 ang;
    s32 s;
    q = Color_GetGrayLevel(c);
    r0 = func_0204925c();
    q = q * 30 / 31;
    w = q + r0;
    ang = w % 30;
    ang = (u32)(ang * 0x888000) << 4 >> 16;
    s = data_02114774[(ang >> 4) * 2];
    h = ((fxm(s, 0xd000) + 0x12000) >> 12) & 0x1f;
    f = h << 12;
    Color_Bgr555ToFx32(x, &r1, &g1, &b1);
    r = FX_Div(fxm(f, r1), 0x1f000) >> 12;
    g = FX_Div(fxm(f, g1), 0x1f000) >> 12;
    b = FX_Div(fxm(f, b1), 0x1f000) >> 12;
    if (r < 0) {
        r = 0;
    } else if (r > 0x1f) {
        r = 0x1f;
    }
    if (g < 0) {
        g = 0;
    } else if (g > 0x1f) {
        g = 0x1f;
    }
    if (b < 0) {
        b = 0;
    } else if (b > 0x1f) {
        b = 0x1f;
    }
    return r | (g << 5) | (b << 10);
}
