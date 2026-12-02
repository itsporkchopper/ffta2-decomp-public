#include "types.h"
extern void GXS_BeginLoadOBJExtPltt(void);
extern void GXS_LoadOBJExtPltt(u32 a, u32 b, u32 c);
extern void GXS_EndLoadOBJExtPltt(void);
void GraphicsTransfer_LoadSubObjExtendedPalette(u32 source, u32 offset, u32 byteCount)
{
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(source, offset, byteCount);
    GXS_EndLoadOBJExtPltt();
}
