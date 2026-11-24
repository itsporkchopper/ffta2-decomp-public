#include "types.h"
typedef struct { u8 pad[0x5fb0]; s32 f5fb0; } C;
extern s32 RangePool_AllocFromEnd(s32 h);
s32 SpriteAnim_AllocPaletteRange(C *c)
{
    if (c->f5fb0 == 0) return -1;
    return RangePool_AllocFromEnd(c->f5fb0);
}
