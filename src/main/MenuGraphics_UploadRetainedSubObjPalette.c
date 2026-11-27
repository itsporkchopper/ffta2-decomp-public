#include "types.h"
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJPltt(u32, u32, u32);
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } gMenuGraphicsUnitStripObjPaletteResource;

void MenuGraphics_UploadRetainedSubObjPalette(void)
{
    gMenuGraphicsUnitStripObjPaletteResource.f18 = 0;
    DC_FlushRange(gMenuGraphicsUnitStripObjPaletteResource.f14, gMenuGraphicsUnitStripObjPaletteResource.f10);
    GXS_LoadOBJPltt(gMenuGraphicsUnitStripObjPaletteResource.f14, gMenuGraphicsUnitStripObjPaletteResource.f18, gMenuGraphicsUnitStripObjPaletteResource.f10);
}
