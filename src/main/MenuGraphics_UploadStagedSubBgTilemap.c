#include "types.h"
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadBG0Scr(u32, u32, u32);
extern void Mem_FreeThunk(u32);
extern char data_02130e34[];
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } data_02130e84;

void MenuGraphics_UploadStagedSubBgTilemap(void)
{
    MenuGraphics_ReleaseSubBgTilemap(data_02130e34, 0, 0);
    data_02130e84.f1c = 0;
    DC_FlushRange(data_02130e84.f18, data_02130e84.f14);
    GXS_LoadBG0Scr(data_02130e84.f18, data_02130e84.f1c, data_02130e84.f14);
    Mem_FreeThunk(data_02130e84.f18);
    data_02130e84.f18 = 0;
}
