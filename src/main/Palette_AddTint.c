#include "types.h"
extern void Color_Bgr555ToFx32(u32 color, s32 *redOut, s32 *greenOut, s32 *blueOut);
extern void Color_BlendFx32Channels(s32 *redOut, s32 *greenOut, s32 *blueOut, s32 startRedFx12, s32 startGreenFx12, s32 startBlueFx12, s32 endRedFx12, s32 endGreenFx12, s32 endBlueFx12, s32 strengthFx12);
void Palette_AddTint(u16 *dst, u16 *src, u32 tint, s32 strength, unsigned long colorCount)
{
    s32 strengthFx12;
    s32 tintRedFx12, tintGreenFx12, tintBlueFx12;
    s32 redFx12, greenFx12, blueFx12;
    s32 targetRedFx12, targetGreenFx12, targetBlueFx12;
    unsigned long i;
    u32 sourceBlueFx12, sourceGreenFx12;
    Color_Bgr555ToFx32(tint, &tintRedFx12, &tintGreenFx12, &tintBlueFx12);
    i = 0;
    strengthFx12 = strength << 12;
    goto cond;
body:
    Color_Bgr555ToFx32(src[i], &redFx12, &greenFx12, &blueFx12);
    targetRedFx12 = redFx12 + tintRedFx12;
    sourceGreenFx12 = greenFx12;
    targetGreenFx12 = sourceGreenFx12 + tintGreenFx12;
    sourceBlueFx12 = blueFx12;
    targetBlueFx12 = sourceBlueFx12 + tintBlueFx12;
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
    Color_BlendFx32Channels(&redFx12, &greenFx12, &blueFx12, redFx12, sourceGreenFx12, sourceBlueFx12, targetRedFx12, targetGreenFx12, targetBlueFx12, strengthFx12);
    dst[i] = (redFx12 >> 12) | ((greenFx12 >> 12) << 5) | ((blueFx12 >> 12) << 10);
    i++;
cond:
    if (i < colorCount) goto body;
}
