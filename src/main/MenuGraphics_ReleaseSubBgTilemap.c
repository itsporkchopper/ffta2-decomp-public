#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, tilemapByteCount; u8 *tilemapData; s32 screenOffset; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern u32 G2S_GetBG0ScrPtr();
extern u32 G2S_GetBG1ScrPtr();
extern u32 G2S_GetBG2ScrPtr();
extern u32 G2S_GetBG3ScrPtr();
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void Mem_FreeAny(u8 *p);
extern void ResourceHeap_Free(u32 a, u8 *p);
extern void Mem_FreeThunk(u8 *p);
void MenuGraphics_ReleaseSubBgTilemap(O *tilemap, u32 bgIndex, s32 clearVram)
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
        if (tilemap->b == 1) {
            Mem_FreeAny(tilemap->tilemapData);
        } else if (tilemap->c == 1) {
            ResourceHeap_Free(4, tilemap->tilemapData);
        } else {
            Mem_FreeThunk(tilemap->tilemapData);
        }
        tilemap->tilemapData = 0;
    }
}
