#include "types.h"
#pragma opt_propagation off
extern void Color_Bgr555ToFx32(u32 color, s32 *redOut, s32 *greenOut, s32 *blueOut);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern s32 Color_GetGrayLevel(u32 color);
extern s32 Timing_GetFrameCounter();
extern const s16 gFxSinCosTable[];
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
u16 Color_PulseTint(u32 sourceColor, u32 tintColor)
{
    s32 tintRedFx12, tintGreenFx12, tintBlueFx12;
    s32 frameCount;
    s32 pulseStrengthFx12;
    s32 r;
    s32 b;
    u32 phaseFrame;
    u16 pulseStrength;
    s32 g;
    s32 q;
    s32 ang;
    s32 sineFx12;
    q = Color_GetGrayLevel(sourceColor);
    frameCount = Timing_GetFrameCounter();
    q = q * 30 / 31;
    phaseFrame = q + frameCount;
    ang = phaseFrame % 30;
    ang = (u32)(ang * 0x888000) << 4 >> 16;
    sineFx12 = gFxSinCosTable[(ang >> 4) * 2];
    pulseStrength = ((fxm(sineFx12, 0xd000) + 0x12000) >> 12) & 0x1f;
    pulseStrengthFx12 = pulseStrength << 12;
    Color_Bgr555ToFx32(tintColor, &tintRedFx12, &tintGreenFx12, &tintBlueFx12);
    r = FX_Div(fxm(pulseStrengthFx12, tintRedFx12), 0x1f000) >> 12;
    g = FX_Div(fxm(pulseStrengthFx12, tintGreenFx12), 0x1f000) >> 12;
    b = FX_Div(fxm(pulseStrengthFx12, tintBlueFx12), 0x1f000) >> 12;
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
