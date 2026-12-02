#include "types.h"
extern void GX_BeginLoadBGExtPltt(void);
extern void GX_LoadBGExtPltt(u32 a, u32 b, u32 c);
extern void GX_EndLoadBGExtPltt(void);
void GraphicsTransfer_LoadMainBgExtendedPalette(u32 source, u32 offset, u32 byteCount)
{
    GX_BeginLoadBGExtPltt();
    GX_LoadBGExtPltt(source, offset, byteCount);
    GX_EndLoadBGExtPltt();
}
