#include "menu_graphics_resource.h"
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *sourceBuffer, s32 destination);
extern void Mem_FreeAny(u8 *ptr);
extern void ResourceHeap_Free(u32 heapId, u8 *address);
extern void Mem_FreeThunk(u8 *ptr);
s32 MenuGraphics_PollTilemapTransfer(MenuGraphicsTilemapResource *tilemap)
{
    if (tilemap->tilemapData == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(tilemap->tilemapData, tilemap->screenOffset) == 0) {
        if (tilemap->useHeapId == 0) {
            if (tilemap->allocByCategory == 1) {
                Mem_FreeAny(tilemap->tilemapData);
            } else if (tilemap->allocFromResourceHeap == 1) {
                ResourceHeap_Free(4, tilemap->tilemapData);
            } else {
                Mem_FreeThunk(tilemap->tilemapData);
            }
            tilemap->tilemapData = 0;
        }
        return 1;
    }
    return 0;
}
