#include "types.h"
extern void Color_Bgr555ToFx32(u32 c, s32 *r, s32 *g, s32 *b);
extern s32 FX_Div(s32 a, s32 b);
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
u16 Color_BlendBgr555(u32 c1, u32 c2, s32 t)
{
    s32 r1, g1, b1, r2, g2, b2;
    s32 r, g, b;
    t = t << 12;
    Color_Bgr555ToFx32(c1, &r1, &g1, &b1);
    Color_Bgr555ToFx32(c2, &r2, &g2, &b2);
    r = (r1 + FX_Div(fxm(r2 - r1, t), 0x1f000)) >> 12;
    g = (g1 + FX_Div(fxm(g2 - g1, t), 0x1f000)) >> 12;
    b = (b1 + FX_Div(fxm(b2 - b1, t), 0x1f000)) >> 12;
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
