#include "menu_graphics_resource.h"

extern MenuGraphicsPaletteResource gItemInfoSharedObjPaletteLoad;

u8 *ItemInfo_GetSharedTexturePaletteSource(void)
{
    if (gItemInfoSharedObjPaletteLoad.paletteData != 0) {
        return gItemInfoSharedObjPaletteLoad.paletteData + 0xe;
    }
    return (u8 *)0x050006e0;
}
