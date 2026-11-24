#include "types.h"
typedef struct { u8 pad[0x5fac]; s32 f5fac; } C;
extern void RangePool_Free(s32 h);
void SpriteAnim_FreeTextureRange(C *c)
{
    if (c->f5fac == 0) return;
    RangePool_Free(c->f5fac);
}
