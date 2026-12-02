#include "sprite_resource.h"
s32 SpriteResource_AllocBuffer(SpriteResourceCache *cache, s32 n)
{
    s32 r = cache->allocPrimaryBuffer(n);
    if (r != 0) return r;
    return cache->allocFallbackBuffer(n);
}
