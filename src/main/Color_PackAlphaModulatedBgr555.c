#include "types.h"
typedef struct { u8 r, g, b, a; } RgbaColor;
u16 Color_PackAlphaModulatedBgr555(RgbaColor *rgba)
{
    s32 alpha;
    if (rgba == 0) {
        return 0;
    }
    alpha = rgba->a;
    if (alpha == 0x1f) {
        return rgba->r | (rgba->g << 5) | (rgba->b << 10);
    }
    return (u8)(rgba->r * alpha / 31) | ((u8)(rgba->g * alpha / 31) << 5) | ((u8)(rgba->b * alpha / 31) << 10);
}
