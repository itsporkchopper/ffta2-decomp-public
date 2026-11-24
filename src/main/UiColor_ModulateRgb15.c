#include "types.h"

#pragma opt_propagation off

u16 UiColor_ModulateRgb15(u16 c1, u8 k, u16 c2)
{
    u8 r1, g1, b1;
    u8 r, g, b;
    r1 = c1 & 0x1f;
    g1 = (c1 & 0x3e0) >> 5;
    b1 = (c1 & 0x7c00) >> 10;
    r = ((c2 & 0x1f) * r1) / 31;
    g = (((c2 & 0x3e0) >> 5) * g1) / 31;
    b = (((c2 & 0x7c00) >> 10) * b1) / 31;
    r = (r * k) / 31;
    g = (g * k) / 31;
    b = (b * k) / 31;
    return r | (g << 5) | (b << 10);
}
