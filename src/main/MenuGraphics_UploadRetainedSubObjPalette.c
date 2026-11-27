#include "types.h"
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJPltt(u32, u32, u32);
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } data_02130dec;

void MenuGraphics_UploadRetainedSubObjPalette(void)
{
    data_02130dec.f18 = 0;
    DC_FlushRange(data_02130dec.f14, data_02130dec.f10);
    GXS_LoadOBJPltt(data_02130dec.f14, data_02130dec.f18, data_02130dec.f10);
}
