#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, tilemapByteCount; u8 *tilemapData; s32 screenOffset; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern void TransferQueue_Push(u32 a, u32 b, u8 *c, u32 d);
void MenuGraphics_QueueSubBgTilemap(O *tilemap, u32 bgIndex)
{
    if (tilemap->screenOffset != -1) {
        return;
    }
    tilemap->screenOffset = 0;
    TransferQueue_Push(bgIndex + 0x18, 0, tilemap->tilemapData, tilemap->tilemapByteCount);
}
