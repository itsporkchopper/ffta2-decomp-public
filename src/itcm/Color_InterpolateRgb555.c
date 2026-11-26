#pragma opt_lifetimes off
#include "types.h"

u32 Color_InterpolateRgb555(s32 a, s32 b, s32 c, s32 d)
{
    s32 x;
    s32 r;
    s32 g;
    s32 bl;

    x = a & 31;
    r = x + d * ((b & 31) - x) / c;
    x = (a >> 5) & 31;
    g = x + d * (((b >> 5) & 31) - x) / c;
    x = (a >> 10) & 31;
    bl = x + d * (((b >> 10) & 31) - x) / c;
    if (r > 0x1f) r = 0x1f;
    if (r < 0) r = 0;
    if (g > 0x1f) g = 0x1f;
    if (g < 0) g = 0;
    if (bl > 0x1f) bl = 0x1f;
    if (bl < 0) bl = 0;
    return r | (g << 5) | (bl << 10);
}
