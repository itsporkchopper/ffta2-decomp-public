#include "types.h"

extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(s32, s32, s32);
extern void GX_EndLoadTexPltt(void);
extern void GraphicsTransfer_LoadLumaChromaTexturePalette(s32, s32, s32);

void GraphicsTransfer_LoadTexturePaletteWithOverride(s32 a, s32 b, s32 c) {
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(a, b, c);
    GX_EndLoadTexPltt();
    GraphicsTransfer_LoadLumaChromaTexturePalette(a, b, c);
}
