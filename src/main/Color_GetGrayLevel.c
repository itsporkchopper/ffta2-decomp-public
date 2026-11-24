#include "types.h"
extern void Color_Bgr555ToFx32(u32 c, s32 *r, s32 *g, s32 *b);
extern s32 FX_Div(s32 a, s32 b);
u32 Color_GetGrayLevel(u32 c)
{
    s32 r, g, b;
    s32 v;
    u32 o;
    Color_Bgr555ToFx32(c, &r, &g, &b);
    v = FX_Div(r + g + b, 0x3000);
    o = (v & -0x1000) + (v < 0x800 ? 0 : 0x1000);
    o = (o << 4) >> 16;
    if (o > 0x1f) o = 0x1f;
    return o;
}
