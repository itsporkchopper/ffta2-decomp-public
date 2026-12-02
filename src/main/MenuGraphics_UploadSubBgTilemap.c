#include "menu_graphics_resource.h"
extern void DC_FlushRange(u8 *address, u32 byteCount);
extern void GXS_LoadBG0Scr(u8 *source, s32 destinationOffset, u32 byteCount);
extern void GXS_LoadBG1Scr(u8 *source, s32 destinationOffset, u32 byteCount);
extern void GXS_LoadBG2Scr(u8 *source, s32 destinationOffset, u32 byteCount);
extern void GXS_LoadBG3Scr(u8 *source, s32 destinationOffset, u32 byteCount);
extern void Mem_FreeAny(u8 *ptr);
extern void ResourceHeap_Free(u32 heapId, u8 *address);
extern void Mem_FreeThunk(u8 *ptr);
void MenuGraphics_UploadSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex)
{
    if (tilemap->screenOffset != -1) {
        return;
    }
    tilemap->screenOffset = 0;
    DC_FlushRange(tilemap->tilemapData, tilemap->tilemapByteCount);
    switch (bgIndex) {
    case 0:
        GXS_LoadBG0Scr(tilemap->tilemapData, tilemap->screenOffset, tilemap->tilemapByteCount);
        break;
    case 1:
        GXS_LoadBG1Scr(tilemap->tilemapData, tilemap->screenOffset, tilemap->tilemapByteCount);
        break;
    case 2:
        GXS_LoadBG2Scr(tilemap->tilemapData, tilemap->screenOffset, tilemap->tilemapByteCount);
        break;
    case 3:
        GXS_LoadBG3Scr(tilemap->tilemapData, tilemap->screenOffset, tilemap->tilemapByteCount);
        break;
    }
    if (tilemap->useHeapId) {
        return;
    }
    if (tilemap->allocByCategory == 1) {
        Mem_FreeAny(tilemap->tilemapData);
    } else if (tilemap->allocFromResourceHeap == 1) {
        ResourceHeap_Free(4, tilemap->tilemapData);
    } else {
        Mem_FreeThunk(tilemap->tilemapData);
    }
    tilemap->tilemapData = 0;
}
