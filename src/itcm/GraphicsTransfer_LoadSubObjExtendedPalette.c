#include "types.h"
extern void GXS_BeginLoadOBJExtPltt(void);
extern void GXS_LoadOBJExtPltt(u32 a, u32 b, u32 c);
extern void GXS_EndLoadOBJExtPltt(void);
void GraphicsTransfer_LoadSubObjExtendedPalette(u32 a, u32 b, u32 c)
{
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(a, b, c);
    GXS_EndLoadOBJExtPltt();
}
