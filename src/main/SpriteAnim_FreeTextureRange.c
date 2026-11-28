#include "types.h"
typedef struct { u8 pad[0x5fac]; s32 texturePool; } SpriteAnimTextureRangePoolPrefixView;
extern void RangePool_Free(s32 pool);
void SpriteAnim_FreeTextureRange(SpriteAnimTextureRangePoolPrefixView *manager)
{
    if (manager->texturePool == 0) return;
    RangePool_Free(manager->texturePool);
}
