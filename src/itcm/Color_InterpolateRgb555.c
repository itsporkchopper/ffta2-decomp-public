#pragma opt_lifetimes off
#include "types.h"

u32 Color_InterpolateRgb555(s32 startColor, s32 endColor, s32 interpolationSpan, s32 interpolationOffset)
{
    s32 x;
    s32 r;
    s32 g;
    s32 bl;

    x = startColor & 31;
    r = x + interpolationOffset * ((endColor & 31) - x) / interpolationSpan;
    x = (startColor >> 5) & 31;
    g = x + interpolationOffset * (((endColor >> 5) & 31) - x) / interpolationSpan;
    x = (startColor >> 10) & 31;
    bl = x + interpolationOffset * (((endColor >> 10) & 31) - x) / interpolationSpan;
    if (r > 0x1f) r = 0x1f;
    if (r < 0) r = 0;
    if (g > 0x1f) g = 0x1f;
    if (g < 0) g = 0;
    if (bl > 0x1f) bl = 0x1f;
    if (bl < 0) bl = 0;
    return r | (g << 5) | (bl << 10);
}
