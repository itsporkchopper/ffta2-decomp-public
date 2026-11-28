#include "types.h"
typedef struct { u8 pad[0x5fb0]; s32 palettePool; } SpriteAnimPaletteRangePoolPrefixView;
extern s32 RangePool_AllocFromEnd(s32 pool);
s32 SpriteAnim_AllocPaletteRange(SpriteAnimPaletteRangePoolPrefixView *manager)
{
    if (manager->palettePool == 0) return -1;
    return RangePool_AllocFromEnd(manager->palettePool);
}
