#include "menu_graphics_resource.h"
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *sourceBuffer, s32 destination);
extern void Mem_FreeThunk(u8 *ptr);
s32 MenuGraphics_PollPaletteTransfer(MenuGraphicsPaletteResource *palette)
{
    if (palette->paletteData == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(palette->paletteData, palette->paletteOffset) == 0) {
        if (!(palette->flags & 1)) {
            Mem_FreeThunk(palette->paletteData);
            palette->paletteData = 0;
        }
        return 1;
    }
    return 0;
}
