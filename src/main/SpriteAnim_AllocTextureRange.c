#include "types.h"
typedef struct { u8 pad[0x5fac]; s32 texturePool; } SpriteAnimTextureRangePoolPrefixView;
extern s32 RangePool_AllocFromEnd(s32 pool);
s32 SpriteAnim_AllocTextureRange(SpriteAnimTextureRangePoolPrefixView *manager)
{
    if (manager->texturePool == 0) return -1;
    return RangePool_AllocFromEnd(manager->texturePool);
}
