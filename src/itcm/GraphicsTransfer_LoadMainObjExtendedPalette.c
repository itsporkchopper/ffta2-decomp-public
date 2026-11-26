#include "types.h"
extern void GX_BeginLoadOBJExtPltt(void);
extern void GX_LoadOBJExtPltt(u32 a, u32 b, u32 c);
extern void GX_EndLoadOBJExtPltt(void);
void GraphicsTransfer_LoadMainObjExtendedPalette(u32 a, u32 b, u32 c)
{
    GX_BeginLoadOBJExtPltt();
    GX_LoadOBJExtPltt(a, b, c);
    GX_EndLoadOBJExtPltt();
}
