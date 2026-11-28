#include "types.h"
typedef struct { u8 pad[0x5fb0]; s32 palettePool; } SpriteAnimPaletteRangePoolPrefixView;
extern void RangePool_Free(s32 pool);
void SpriteAnim_FreePaletteRange(SpriteAnimPaletteRangePoolPrefixView *manager)
{
    if (manager->palettePool == 0) return;
    RangePool_Free(manager->palettePool);
}
