#include "types.h"
extern u16 Color_ClampChannel(s32 v);
extern void UnitActor_BindPaletteOverride(void *o);
extern void (*const gPaletteColorTransforms[])(s32, s32, s32, s32 *, s32 *, s32 *);
typedef struct { u8 p[0xe4]; u16 *paletteBuffer; u16 *sourcePalette; u16 paletteSizeBytes; } O;

void UnitActor_BlendPalette(O *actor, s32 color, s32 blendWeight, s32 mode)
{
    s32 r;
    s32 sourceRed;
    s32 colorRed;
    s32 g;
    u16 colorCount;
    s32 sourceColor;
    s32 sourceGreen;
    s32 sourceBlue;
    s32 colorGreen;
    u16 i;
    void (*transformColor)(s32, s32, s32, s32 *, s32 *, s32 *);
    s32 colorBlue;
    s32 b;
    if (actor->paletteBuffer == 0 || actor->sourcePalette == 0) return;
    colorRed = color & 0x1f;
    colorGreen = (color >> 5) & 0x1f;
    colorBlue = (color >> 10) & 0x1f;
    colorCount = (s32)actor->paletteSizeBytes >> 1;
    transformColor = gPaletteColorTransforms[mode];
    i = 0;
    goto cond;
body:
    sourceColor = actor->sourcePalette[i];
    r = sourceColor & 0x1f;
    g = (sourceColor >> 5) & 0x1f;
    b = (sourceColor >> 10) & 0x1f;
    sourceRed = r; sourceGreen = g; sourceBlue = b;
    transformColor(colorRed, colorGreen, colorBlue, &r, &g, &b);
    r = Color_ClampChannel(sourceRed + ((blendWeight * (r - sourceRed)) >> 5));
    g = Color_ClampChannel(sourceGreen + ((blendWeight * (g - sourceGreen)) >> 5));
    b = Color_ClampChannel(sourceBlue + ((blendWeight * (b - sourceBlue)) >> 5));
    actor->paletteBuffer[i] = r | (g << 5) | (b << 10);
    i++;
cond:
    if (i < colorCount) goto body;
    UnitActor_BindPaletteOverride(actor);
}
