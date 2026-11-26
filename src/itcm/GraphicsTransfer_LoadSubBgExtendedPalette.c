#include "types.h"
extern void GXS_BeginLoadBGExtPltt(void);
extern void GXS_LoadBGExtPltt(u32 a, u32 b, u32 c);
extern void GXS_EndLoadBGExtPltt(void);
void GraphicsTransfer_LoadSubBgExtendedPalette(u32 a, u32 b, u32 c)
{
    GXS_BeginLoadBGExtPltt();
    GXS_LoadBGExtPltt(a, b, c);
    GXS_EndLoadBGExtPltt();
}
