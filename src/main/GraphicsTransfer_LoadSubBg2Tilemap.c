#include "types.h"
extern void GXS_LoadBG2Scr(u32 source, u32 destinationOffset, u32 byteCount);
void GraphicsTransfer_LoadSubBg2Tilemap(u32 source, u32 destinationOffset, u32 byteCount)
{
    GXS_LoadBG2Scr(source, destinationOffset, byteCount);
}
