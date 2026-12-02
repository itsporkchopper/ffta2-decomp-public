#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
extern void Color_Bgr555ToFx32(u32 color, s32 *redOut, s32 *greenOut, s32 *blueOut);
#define fxm(a,b) ((s32)(((s64)(a)*(b)+0x800LL)>>12))
u32 Color_GetWeightedGrayLevel(u32 color)
{
    s32 redFx12, greenFx12, blueFx12;
    s32 weightedGrayFx12;
    u32 grayLevel;
    Color_Bgr555ToFx32(color, &redFx12, &greenFx12, &blueFx12);
    { s32 greenContributionFx12 = fxm(greenFx12, 0x963); s32 redContributionFx12 = fxm(redFx12, 0x4c8); s32 blueContributionFx12 = fxm(blueFx12, 0x1d5); weightedGrayFx12 = blueContributionFx12 + (redContributionFx12 + greenContributionFx12); }
    grayLevel = (weightedGrayFx12 & -0x1000) + (weightedGrayFx12 < 0x800 ? 0 : 0x1000);
    grayLevel = (grayLevel << 4) >> 16;
    if (grayLevel > 0x1f) grayLevel = 0x1f;
    return grayLevel;
}
