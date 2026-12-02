#include "types.h"
extern void Color_Bgr555ToFx32(u32 color, s32 *redOut, s32 *greenOut, s32 *blueOut);
extern s32 FX_Div(s32 numerator, s32 denominator);
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
u16 Color_BlendBgr555(u32 startColor, u32 endColor, s32 strength)
{
    s32 startRedFx12, startGreenFx12, startBlueFx12, endRedFx12, endGreenFx12, endBlueFx12;
    s32 r, g, b;
    strength = strength << 12;
    Color_Bgr555ToFx32(startColor, &startRedFx12, &startGreenFx12, &startBlueFx12);
    Color_Bgr555ToFx32(endColor, &endRedFx12, &endGreenFx12, &endBlueFx12);
    r = (startRedFx12 + FX_Div(fxm(endRedFx12 - startRedFx12, strength), 0x1f000)) >> 12;
    g = (startGreenFx12 + FX_Div(fxm(endGreenFx12 - startGreenFx12, strength), 0x1f000)) >> 12;
    b = (startBlueFx12 + FX_Div(fxm(endBlueFx12 - startBlueFx12, strength), 0x1f000)) >> 12;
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
