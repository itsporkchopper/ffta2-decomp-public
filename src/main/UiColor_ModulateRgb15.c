#include "types.h"

#pragma opt_propagation off

u16 UiColor_ModulateRgb15(u16 baseColor, u8 intensity, u16 tintColor)
{
    u8 r1, g1, b1;
    u8 r, g, b;
    r1 = baseColor & 0x1f;
    g1 = (baseColor & 0x3e0) >> 5;
    b1 = (baseColor & 0x7c00) >> 10;
    r = ((tintColor & 0x1f) * r1) / 31;
    g = (((tintColor & 0x3e0) >> 5) * g1) / 31;
    b = (((tintColor & 0x7c00) >> 10) * b1) / 31;
    r = (r * intensity) / 31;
    g = (g * intensity) / 31;
    b = (b * intensity) / 31;
    return r | (g << 5) | (b << 10);
}
