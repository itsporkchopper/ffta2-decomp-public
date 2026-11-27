#include "types.h"

extern struct { u8 pad[0x14]; u8 *f14; } gItemInfoSharedObjPaletteLoad;

u8 *ItemInfo_GetSharedTexturePaletteSource(void)
{
    if (gItemInfoSharedObjPaletteLoad.f14 != 0) {
        return gItemInfoSharedObjPaletteLoad.f14 + 0xe;
    }
    return (u8 *)0x050006e0;
}
