#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, f14; u8 *tilemapData; s32 screenOffset; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *a, s32 b);
extern void Mem_FreeAny(u8 *p);
extern void ResourceHeap_Free(u32 a, u8 *p);
extern void Mem_FreeThunk(u8 *p);
s32 MenuGraphics_PollTilemapTransfer(O *tilemap)
{
    if (tilemap->tilemapData == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(tilemap->tilemapData, tilemap->screenOffset) == 0) {
        if (tilemap->a == 0) {
            if (tilemap->b == 1) {
                Mem_FreeAny(tilemap->tilemapData);
            } else if (tilemap->c == 1) {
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
