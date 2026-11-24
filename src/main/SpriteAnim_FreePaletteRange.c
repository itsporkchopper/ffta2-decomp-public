#include "types.h"
typedef struct { u8 pad[0x5fb0]; s32 f5fb0; } C;
extern void RangePool_Free(s32 h);
void SpriteAnim_FreePaletteRange(C *c)
{
    if (c->f5fb0 == 0) return;
    RangePool_Free(c->f5fb0);
}
