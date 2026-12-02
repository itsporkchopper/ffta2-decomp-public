#include "types.h"
extern void GXS_BeginLoadBGExtPltt(void);
extern void GXS_LoadBGExtPltt(u32 a, u32 b, u32 c);
extern void GXS_EndLoadBGExtPltt(void);
void GraphicsTransfer_LoadSubBgExtendedPalette(u32 source, u32 offset, u32 byteCount)
{
    GXS_BeginLoadBGExtPltt();
    GXS_LoadBGExtPltt(source, offset, byteCount);
    GXS_EndLoadBGExtPltt();
}
