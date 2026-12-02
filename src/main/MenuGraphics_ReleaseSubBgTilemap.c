#include "menu_graphics_resource.h"
extern u32 G2S_GetBG0ScrPtr();
extern u32 G2S_GetBG1ScrPtr();
extern u32 G2S_GetBG2ScrPtr();
extern u32 G2S_GetBG3ScrPtr();
extern void MI_CpuFill8(u32 destination, u32 fillValue, u32 byteCount);
extern void Mem_FreeAny(u8 *ptr);
extern void ResourceHeap_Free(u32 heapId, u8 *address);
extern void Mem_FreeThunk(u8 *ptr);
void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex, s32 clearVram)
{
    if (tilemap->screenOffset != -1) {
        if (clearVram != 0) {
            u32 screenAddress;
            switch (bgIndex) {
            case 0:
                screenAddress = G2S_GetBG0ScrPtr();
                break;
            case 1:
                screenAddress = G2S_GetBG1ScrPtr();
                break;
            case 2:
                screenAddress = G2S_GetBG2ScrPtr();
                break;
            case 3:
                screenAddress = G2S_GetBG3ScrPtr();
                break;
            }
            MI_CpuFill8(screenAddress, 0, tilemap->tilemapByteCount);
        }
        tilemap->screenOffset = -1;
    }
    if (tilemap->tilemapData != 0) {
        if (tilemap->allocByCategory == 1) {
            Mem_FreeAny(tilemap->tilemapData);
        } else if (tilemap->allocFromResourceHeap == 1) {
            ResourceHeap_Free(4, tilemap->tilemapData);
        } else {
            Mem_FreeThunk(tilemap->tilemapData);
        }
        tilemap->tilemapData = 0;
    }
}
