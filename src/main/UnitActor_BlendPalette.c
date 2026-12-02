#include "types.h"
#include "unit_actor.h"
extern u16 Color_ClampChannel(s32 v);
extern void UnitActor_BindPaletteOverride(void *actor);
extern void Color_AddChannels(s32, s32, s32, s32 *, s32 *, s32 *);
extern void Color_SubtractChannels(s32, s32, s32, s32 *, s32 *, s32 *);
extern void Color_MultiplyChannels(s32, s32, s32, s32 *, s32 *, s32 *);
extern void Color_TintGrayChannels(s32, s32, s32, s32 *, s32 *, s32 *);
void (*const gPaletteColorTransforms[4])(s32, s32, s32, s32 *, s32 *, s32 *) = {
    Color_AddChannels,
    Color_SubtractChannels,
    Color_MultiplyChannels,
    Color_TintGrayChannels,
};

void UnitActor_BlendPalette(UnitActor *actor, s32 color, s32 blendWeight, s32 mode)
{
    s32 resultRed;
    s32 sourceRed;
    s32 colorRed;
    s32 resultGreen;
    u16 colorCount;
    s32 sourceColor;
    s32 sourceGreen;
    s32 sourceBlue;
    s32 colorGreen;
    u16 i;
    void (*transformColor)(s32, s32, s32, s32 *, s32 *, s32 *);
    s32 colorBlue;
    s32 resultBlue;
    if (actor->paletteBuffer == 0 || actor->sourcePalette == 0) return;
    colorRed = color & 0x1f;
    colorGreen = (color >> 5) & 0x1f;
    colorBlue = (color >> 10) & 0x1f;
    colorCount = (s32)actor->paletteByteCount >> 1;
    transformColor = gPaletteColorTransforms[mode];
    i = 0;
    goto cond;
body:
    sourceColor = ((u16 *)actor->sourcePalette)[i];
    resultRed = sourceColor & 0x1f;
    resultGreen = (sourceColor >> 5) & 0x1f;
    resultBlue = (sourceColor >> 10) & 0x1f;
    sourceRed = resultRed; sourceGreen = resultGreen; sourceBlue = resultBlue;
    transformColor(colorRed, colorGreen, colorBlue, &resultRed, &resultGreen, &resultBlue);
    resultRed = Color_ClampChannel(sourceRed + ((blendWeight * (resultRed - sourceRed)) >> 5));
    resultGreen = Color_ClampChannel(sourceGreen + ((blendWeight * (resultGreen - sourceGreen)) >> 5));
    resultBlue = Color_ClampChannel(sourceBlue + ((blendWeight * (resultBlue - sourceBlue)) >> 5));
    ((u16 *)actor->paletteBuffer)[i] = resultRed | (resultGreen << 5) | (resultBlue << 10);
    i++;
cond:
    if (i < colorCount) goto body;
    UnitActor_BindPaletteOverride(actor);
}
