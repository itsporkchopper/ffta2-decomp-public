#include "menu_graphics_resource.h"
extern void MI_CpuFill8(u32 destination, u32 fillValue, u32 byteCount);
extern void Mem_FreeThunk(u8 *ptr);
void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *palette, s32 clearPalette)
{
    if (palette->paletteOffset != -1) {
        if (clearPalette != 0) {
            MI_CpuFill8(0x5000600, 0, 0x200);
        }
        palette->paletteOffset = -1;
    }
    if (palette->paletteData != 0) {
        Mem_FreeThunk(palette->paletteData);
        palette->paletteData = 0;
    }
}
