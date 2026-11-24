#include "types.h"
extern void Color_Bgr555ToFx32(u32 c, s32 *r, s32 *g, s32 *b);
extern void Color_BlendFx32Channels(s32 *o0, s32 *o1, s32 *o2, s32 f0, s32 f1, s32 f2, s32 t0, s32 t1, s32 t2, s32 t);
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
