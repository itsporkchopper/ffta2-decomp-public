#include "sprite_resource.h"
extern void RangePool_Free(s32 pool, u32 rangeStart);
void SpriteAnim_FreeTextureRange(SpriteAnimManager *manager, u32 rangeStart)
{
    if (manager->texturePool == 0) return;
    RangePool_Free(manager->texturePool, rangeStart);
}
