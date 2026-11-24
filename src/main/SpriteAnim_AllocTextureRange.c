#include "types.h"
typedef struct { u8 pad[0x5fac]; s32 f5fac; } C;
extern s32 RangePool_AllocFromEnd(s32 h);
s32 SpriteAnim_AllocTextureRange(C *c)
{
    if (c->f5fac == 0) return -1;
    return RangePool_AllocFromEnd(c->f5fac);
}
