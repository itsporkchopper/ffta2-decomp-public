#include "types.h"
typedef struct {
    u8 pad[0x3dd4];
    u32 animationTable; u32 (*allocPrimaryBuffer)(u32);
} C;
typedef struct { u16 decodedSize; u16 b; u8 compressedData[1]; } Q;
extern void MI_UncompressLZ8(void *d, u32 n);
void SpriteResource_DecodeAnimationTable(C *cache, Q *encodedTable)
{
    cache->animationTable = cache->allocPrimaryBuffer(encodedTable->decodedSize);
    MI_UncompressLZ8(encodedTable->compressedData, cache->animationTable);
}
