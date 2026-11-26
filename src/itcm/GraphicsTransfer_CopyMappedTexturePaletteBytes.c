#include "types.h"
extern void GX_BeginLoadTexPltt(void);
extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
extern void GX_EndLoadTexPltt(void);
void GraphicsTransfer_CopyMappedTexturePaletteBytes(u32 a, u32 b, u32 c)
{
    GX_BeginLoadTexPltt();
    MI_CpuCopy8(a, b, c);
    GX_EndLoadTexPltt();
}
