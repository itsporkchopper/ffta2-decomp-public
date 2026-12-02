#include "types.h"
extern void Color_Bgr555ToFx32(u32 color, s32 *redOut, s32 *greenOut, s32 *blueOut);
extern void Color_BlendFx32Channels(s32 *redOut, s32 *greenOut, s32 *blueOut, s32 startRedFx12, s32 startGreenFx12, s32 startBlueFx12, s32 endRedFx12, s32 endGreenFx12, s32 endBlueFx12, s32 strengthFx12);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern u32 Color_GetWeightedGrayLevel(u32 color);
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void Palette_TintByGrayLevel(u16 *dst, u16 *src, u32 tint, s32 strength, u32 colorCount)
{
    s32 tintRedFx12, tintGreenFx12, tintBlueFx12;
    s32 redFx12, greenFx12, blueFx12;
    s32 targetRedFx12, targetGreenFx12, targetBlueFx12;
    u32 i;
    s32 strengthFx12;
    s32 grayFx12;
    Color_Bgr555ToFx32(tint, &tintRedFx12, &tintGreenFx12, &tintBlueFx12);
    strengthFx12 = strength << 12;
    i = 0;
    goto cond;
body:
    grayFx12 = Color_GetWeightedGrayLevel(src[i]) << 12;
    Color_Bgr555ToFx32(src[i], &redFx12, &greenFx12, &blueFx12);
    targetRedFx12 = FX_Div(fxm(tintRedFx12, grayFx12), 0x1f000);
    targetGreenFx12 = FX_Div(fxm(tintGreenFx12, grayFx12), 0x1f000);
    targetBlueFx12 = FX_Div(fxm(tintBlueFx12, grayFx12), 0x1f000);
    if (targetRedFx12 < 0) {
        targetRedFx12 = 0;
    } else if (targetRedFx12 > 0x1f000) {
        targetRedFx12 = 0x1f000;
    }
    if (targetGreenFx12 < 0) {
        targetGreenFx12 = 0;
    } else if (targetGreenFx12 > 0x1f000) {
        targetGreenFx12 = 0x1f000;
    }
    if (targetBlueFx12 < 0) {
        targetBlueFx12 = 0;
    } else if (targetBlueFx12 > 0x1f000) {
        targetBlueFx12 = 0x1f000;
    }
    Color_BlendFx32Channels(&redFx12, &greenFx12, &blueFx12, redFx12, greenFx12, blueFx12, targetRedFx12, targetGreenFx12, targetBlueFx12, strengthFx12);
    dst[i] = (redFx12 >> 12) | ((greenFx12 >> 12) << 5) | ((blueFx12 >> 12) << 10);
    i++;
cond:
    if (i < colorCount) goto body;
}
