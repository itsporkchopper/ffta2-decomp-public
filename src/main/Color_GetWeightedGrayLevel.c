#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
extern void Color_Bgr555ToFx32(u32 c, s32 *r, s32 *g, s32 *b);
#define fxm(a,b) ((s32)(((s64)(a)*(b)+0x800LL)>>12))
u32 Color_GetWeightedGrayLevel(u32 c)
{
    s32 r, g, b;
    s32 v;
    u32 o;
    Color_Bgr555ToFx32(c, &r, &g, &b);
    { s32 t1 = fxm(g, 0x963); s32 t0 = fxm(r, 0x4c8); s32 t2 = fxm(b, 0x1d5); v = t2 + (t0 + t1); }
    o = (v & -0x1000) + (v < 0x800 ? 0 : 0x1000);
    o = (o << 4) >> 16;
    if (o > 0x1f) o = 0x1f;
    return o;
}
