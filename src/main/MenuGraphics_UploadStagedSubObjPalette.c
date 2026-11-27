#include "types.h"
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJPltt(u32, u32, u32);
extern void Mem_FreeThunk(u32);
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } data_02130dc8;

void MenuGraphics_UploadStagedSubObjPalette(void)
{
    data_02130dc8.f18 = 0;
    DC_FlushRange(data_02130dc8.f14, data_02130dc8.f10);
    GXS_LoadOBJPltt(data_02130dc8.f14, data_02130dc8.f18, data_02130dc8.f10);
    Mem_FreeThunk(data_02130dc8.f14);
    data_02130dc8.f14 = 0;
}
