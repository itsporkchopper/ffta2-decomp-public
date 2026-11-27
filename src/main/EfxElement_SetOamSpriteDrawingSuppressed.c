#include "types.h"

extern u32 gEfxOamSpriteDrawingEnabled;

void EfxElement_SetOamSpriteDrawingSuppressed(s32 a)
{
    gEfxOamSpriteDrawingEnabled = (a == 0);
}
