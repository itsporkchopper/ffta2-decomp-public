#include "types.h"

extern s32 _s32_div_f(s32 numerator, s32 denominator);

u32 func_01ff9808(s32 a, s32 b, s32 c, s32 d)
{
    s32 bl;
    s32 g;
    s32 x2;
    s32 r;
    s32 x1;
    s32 x3;

    x1 = a & 31;
    r = (s32)((u32)x1 + (u32)_s32_div_f((s32)((u32)d * (u32)((b & 31) - (s32)x1)), c));
    x2 = (a >> 5) & 31;
    g = (s32)((u32)x2 + (u32)_s32_div_f((s32)((u32)d * (u32)(((b >> 5) & 31) - (s32)x2)), c));
    x3 = (a >> 10) & 31;
    bl = (s32)((u32)x3 + (u32)_s32_div_f((s32)((u32)d * (u32)(((b >> 10) & 31) - (s32)x3)), c));
    if (r > 0x1f) r = 0x1f;
    if (r < 0) r = 0;
    if (g > 0x1f) g = 0x1f;
    if (g < 0) g = 0;
    if (bl > 0x1f) bl = 0x1f;
    if (bl < 0) bl = 0;
    return r | (g << 5) | (bl << 10);
}
