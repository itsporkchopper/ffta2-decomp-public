#include "types.h"
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJPltt(u32, u32, u32);
extern void Mem_FreeThunk(u32);
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } gMenuGraphicsSharedSubObjPaletteResource7;

void MenuGraphics_UploadStagedSubObjPalette(void)
{
    gMenuGraphicsSharedSubObjPaletteResource7.f18 = 0;
    DC_FlushRange(gMenuGraphicsSharedSubObjPaletteResource7.f14, gMenuGraphicsSharedSubObjPaletteResource7.f10);
    GXS_LoadOBJPltt(gMenuGraphicsSharedSubObjPaletteResource7.f14, gMenuGraphicsSharedSubObjPaletteResource7.f18, gMenuGraphicsSharedSubObjPaletteResource7.f10);
    Mem_FreeThunk(gMenuGraphicsSharedSubObjPaletteResource7.f14);
    gMenuGraphicsSharedSubObjPaletteResource7.f14 = 0;
}
