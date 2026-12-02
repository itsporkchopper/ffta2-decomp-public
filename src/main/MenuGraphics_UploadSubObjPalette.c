#include "menu_graphics_resource.h"
extern void DC_FlushRange(u8 *address, u32 byteCount);
extern void GXS_LoadOBJPltt(u8 *source, s32 destinationOffset, u32 byteCount);
extern void Mem_FreeThunk(u8 *ptr);
void MenuGraphics_UploadSubObjPalette(MenuGraphicsPaletteResource *palette)
{
    if (palette->paletteOffset != -1) {
        return;
    }
    palette->paletteOffset = 0;
    DC_FlushRange(palette->paletteData, palette->paletteByteCount);
    GXS_LoadOBJPltt(palette->paletteData, palette->paletteOffset, palette->paletteByteCount);
    if (palette->flags & 1) {
        return;
    }
    Mem_FreeThunk(palette->paletteData);
    palette->paletteData = 0;
}
