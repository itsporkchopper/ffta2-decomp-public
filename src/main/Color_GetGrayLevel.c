#include "types.h"
extern void Color_Bgr555ToFx32(u32 color, s32 *redOut, s32 *greenOut, s32 *blueOut);
extern s32 FX_Div(s32 numerator, s32 denominator);
u32 Color_GetGrayLevel(u32 color)
{
    s32 r, g, b;
    s32 averageFx12;
    u32 grayLevel;
    Color_Bgr555ToFx32(color, &r, &g, &b);
    averageFx12 = FX_Div(r + g + b, 0x3000);
    grayLevel = (averageFx12 & -0x1000) + (averageFx12 < 0x800 ? 0 : 0x1000);
    grayLevel = (grayLevel << 4) >> 16;
    if (grayLevel > 0x1f) grayLevel = 0x1f;
    return grayLevel;
}
