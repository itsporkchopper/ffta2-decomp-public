#include "menu_graphics_resource.h"
extern void TransferQueue_Push(u32 transferKind, u32 destination, u8 *sourceBuffer, u32 byteCount);
void MenuGraphics_QueueSubBgPaletteUpdate(MenuGraphicsPaletteResource *palette)
{
    palette->paletteOffset = 0;
    TransferQueue_Push(0x1f, 0, palette->paletteData, palette->paletteByteCount);
}
