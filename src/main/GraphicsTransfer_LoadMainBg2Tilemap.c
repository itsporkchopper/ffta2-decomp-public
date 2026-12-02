#include "types.h"
extern void GX_LoadBG2Scr(u32 source, u32 b, u32 c);
void GraphicsTransfer_LoadMainBg2Tilemap(u32 source, u32 b, u32 c)
{
    GX_LoadBG2Scr(source, b, c);
}
