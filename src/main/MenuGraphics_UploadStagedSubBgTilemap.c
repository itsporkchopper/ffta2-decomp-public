#include "types.h"
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadBG0Scr(u32, u32, u32);
extern void Mem_FreeThunk(u32);
extern char gMenuGraphicsSharedSubBg0TilemapResource6[];
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } gMenuGraphicsSharedSubBg0TilemapResource;

void MenuGraphics_UploadStagedSubBgTilemap(void)
{
    MenuGraphics_ReleaseSubBgTilemap(gMenuGraphicsSharedSubBg0TilemapResource6, 0, 0);
    gMenuGraphicsSharedSubBg0TilemapResource.f1c = 0;
    DC_FlushRange(gMenuGraphicsSharedSubBg0TilemapResource.f18, gMenuGraphicsSharedSubBg0TilemapResource.f14);
    GXS_LoadBG0Scr(gMenuGraphicsSharedSubBg0TilemapResource.f18, gMenuGraphicsSharedSubBg0TilemapResource.f1c, gMenuGraphicsSharedSubBg0TilemapResource.f14);
    Mem_FreeThunk(gMenuGraphicsSharedSubBg0TilemapResource.f18);
    gMenuGraphicsSharedSubBg0TilemapResource.f18 = 0;
}
