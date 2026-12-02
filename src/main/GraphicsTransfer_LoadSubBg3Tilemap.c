#include "types.h"
extern void GXS_LoadBG3Scr(u32 source, u32 destinationOffset, u32 byteCount);
void GraphicsTransfer_LoadSubBg3Tilemap(u32 source, u32 destinationOffset, u32 byteCount)
{
    GXS_LoadBG3Scr(source, destinationOffset, byteCount);
}
