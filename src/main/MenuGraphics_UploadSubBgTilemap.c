#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, tilemapByteCount; u8 *tilemapData; s32 screenOffset; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadBG0Scr(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG1Scr(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG2Scr(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG3Scr(u8 *a, s32 b, u32 c);
extern void Mem_FreeAny(u8 *p);
extern void ResourceHeap_Free(u32 a, u8 *p);
extern void Mem_FreeThunk(u8 *p);
void MenuGraphics_UploadSubBgTilemap(O *tilemap, u32 bgIndex)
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
    if (tilemap->a) {
        return;
    }
    if (tilemap->b == 1) {
        Mem_FreeAny(tilemap->tilemapData);
    } else if (tilemap->c == 1) {
        ResourceHeap_Free(4, tilemap->tilemapData);
    } else {
        Mem_FreeThunk(tilemap->tilemapData);
    }
    tilemap->tilemapData = 0;
}
