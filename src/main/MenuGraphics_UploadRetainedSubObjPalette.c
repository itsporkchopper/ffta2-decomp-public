#include "menu_graphics_shared_sub_resources.h"
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJPltt(u32, u32, u32);

void MenuGraphics_UploadRetainedSubObjPalette(void)
{
    gMenuGraphicsUnitStripObjPaletteResource.paletteOffset = 0;
    DC_FlushRange((u32)gMenuGraphicsUnitStripObjPaletteResource.paletteData, gMenuGraphicsUnitStripObjPaletteResource.paletteByteCount);
    GXS_LoadOBJPltt((u32)gMenuGraphicsUnitStripObjPaletteResource.paletteData, gMenuGraphicsUnitStripObjPaletteResource.paletteOffset, gMenuGraphicsUnitStripObjPaletteResource.paletteByteCount);
}
