#include "sprite_resource.h"
extern s32 RangePool_AllocFromEnd(s32 pool, u32 size);
s32 SpriteAnim_AllocTextureRange(SpriteAnimManager *manager, u32 size)
{
    if (manager->texturePool == 0) return -1;
    return RangePool_AllocFromEnd(manager->texturePool, size);
}
