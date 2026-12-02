#include "types.h"

extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(s32, s32, s32);
extern void GX_EndLoadTexPltt(void);
extern void GraphicsTransfer_LoadLumaChromaTexturePalette(s32, s32, s32);

void GraphicsTransfer_LoadTexturePaletteWithOverride(s32 source, s32 offset, s32 byteCount) {
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(source, offset, byteCount);
    GX_EndLoadTexPltt();
    GraphicsTransfer_LoadLumaChromaTexturePalette(source, offset, byteCount);
}
