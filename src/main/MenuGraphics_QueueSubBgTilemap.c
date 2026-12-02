#include "menu_graphics_resource.h"
extern void TransferQueue_Push(u32 transferKind, u32 destination, u8 *sourceBuffer, u32 byteCount);
void MenuGraphics_QueueSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex)
{
    if (tilemap->screenOffset != -1) {
        return;
    }
    tilemap->screenOffset = 0;
    TransferQueue_Push(bgIndex + 0x18, 0, tilemap->tilemapData, tilemap->tilemapByteCount);
}
