#include "menu_graphics_resource.h"
extern void TransferQueue_Push(u32 transferKind, s32 destination, u8 *sourceBuffer, u32 byteCount);
void MenuGraphics_QueueSubBgTilemapUpdate(MenuGraphicsTilemapResource *tilemap, u32 bgIndex)
{
    if (tilemap->screenOffset == -1) {
        tilemap->screenOffset = 0;
    }
    TransferQueue_Push(bgIndex + 0x18, tilemap->screenOffset, tilemap->tilemapData, tilemap->tilemapByteCount);
}
