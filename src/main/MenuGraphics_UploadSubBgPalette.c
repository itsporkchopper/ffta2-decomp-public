#include "menu_graphics_resource.h"
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadBGPltt(u8 *src, s32 dst, u32 size);
extern void Mem_FreeThunk(u8 *ptr);
void MenuGraphics_UploadSubBgPalette(MenuGraphicsPaletteResource *palette)
{
    if (palette->paletteOffset != -1) {
        return;
    }
    palette->paletteOffset = 0;
    DC_FlushRange(palette->paletteData, palette->paletteByteCount);
    GXS_LoadBGPltt(palette->paletteData, palette->paletteOffset, palette->paletteByteCount);
    if (palette->flags & 1) {
        return;
    }
    Mem_FreeThunk(palette->paletteData);
    palette->paletteData = 0;
}
