#include "types.h"
extern u8 gSubOamBuffer[];
extern void DC_FlushRange(void *p, u32 n);
extern void GXS_LoadOAM(void *p, u32 v, u32 n);
void MenuGraphics_UploadSubOam(void)
{
    DC_FlushRange(gSubOamBuffer, 0x400);
    GXS_LoadOAM(gSubOamBuffer, 0, 0x400);
}
