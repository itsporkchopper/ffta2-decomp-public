#include "sprite_resource.h"
typedef struct { u16 decodedSize; u16 b; u8 compressedData[1]; } Q;
extern void MI_UncompressLZ8(void *d, u32 n);
void SpriteResource_DecodeAnimationTable(SpriteResourceCache *cache, Q *encodedTable)
{
    cache->animationTable = cache->allocPrimaryBuffer(encodedTable->decodedSize);
    MI_UncompressLZ8(encodedTable->compressedData, cache->animationTable);
}
