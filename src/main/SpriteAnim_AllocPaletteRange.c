#include "sprite_resource.h"
extern s32 RangePool_AllocFromEnd(s32 pool, u32 size);
s32 SpriteAnim_AllocPaletteRange(SpriteAnimManager *manager, u32 size)
{
    if (manager->palettePool == 0) return -1;
    return RangePool_AllocFromEnd(manager->palettePool, size);
}
