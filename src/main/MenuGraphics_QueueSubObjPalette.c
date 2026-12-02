#include "menu_graphics_resource.h"
extern void TransferQueue_Push(u32 transferKind, u32 destination, u8 *sourceBuffer, u32 byteCount);
void MenuGraphics_QueueSubObjPalette(MenuGraphicsPaletteResource *palette)
{
    if (palette->paletteOffset != -1) {
        return;
    }
    palette->paletteOffset = 0;
    TransferQueue_Push(0x1e, 0, palette->paletteData, palette->paletteByteCount);
}
