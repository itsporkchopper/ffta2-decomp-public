#include "menu_graphics_shared_sub_resources.h"
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJPltt(u32, u32, u32);
extern void Mem_FreeThunk(u32);

void MenuGraphics_UploadStagedSubObjPalette(void)
{
    gMenuGraphicsSharedSubObjPaletteResource7.paletteOffset = 0;
    DC_FlushRange((u32)gMenuGraphicsSharedSubObjPaletteResource7.paletteData, gMenuGraphicsSharedSubObjPaletteResource7.paletteByteCount);
    GXS_LoadOBJPltt((u32)gMenuGraphicsSharedSubObjPaletteResource7.paletteData, gMenuGraphicsSharedSubObjPaletteResource7.paletteOffset, gMenuGraphicsSharedSubObjPaletteResource7.paletteByteCount);
    Mem_FreeThunk((u32)gMenuGraphicsSharedSubObjPaletteResource7.paletteData);
    gMenuGraphicsSharedSubObjPaletteResource7.paletteData = 0;
}
