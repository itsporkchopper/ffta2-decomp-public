#include "types.h"

extern u32 data_0211c10c;

void EfxElement_SetOamSpriteDrawingSuppressed(s32 a)
{
    data_0211c10c = (a == 0);
}
