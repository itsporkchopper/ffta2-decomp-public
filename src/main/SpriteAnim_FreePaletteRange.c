#include "sprite_resource.h"
extern void RangePool_Free(s32 pool, u32 rangeStart);
void SpriteAnim_FreePaletteRange(SpriteAnimManager *manager, u32 rangeStart)
{
    if (manager->palettePool == 0) return;
    RangePool_Free(manager->palettePool, rangeStart);
}
