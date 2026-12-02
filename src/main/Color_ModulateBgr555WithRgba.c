#include "types.h"
typedef struct { u8 r, g, b, a; } RgbaColor;
#pragma opt_propagation off
u16 Color_ModulateBgr555WithRgba(RgbaColor *rgba, s32 modulateColor)
{
    u8 modulateGreen;
    u8 modulateBlue;
    s32 alpha;
    u8 modulateRed;
    u8 r;
    u8 g;
    u8 b;
    if (rgba == 0) {
        return 0;
    }
    if (modulateColor == 0x7fff) {
        r = rgba->r;
        g = rgba->g;
        b = rgba->b;
    } else {
        modulateRed = modulateColor & 0x1f;
        modulateGreen = (modulateColor & 0x3e0) >> 5;
        modulateBlue = (modulateColor & 0x7c00) >> 10;
        r = modulateRed * rgba->r / 31;
        g = modulateGreen * rgba->g / 31;
        b = modulateBlue * rgba->b / 31;
    }
    alpha = rgba->a;
    if (alpha == 0x1f) {
        return r | (g << 5) | (b << 10);
    }
    r = r * alpha / 31;
    g = g * alpha / 31;
    b = b * alpha / 31;
    return r | (g << 5) | (b << 10);
}
