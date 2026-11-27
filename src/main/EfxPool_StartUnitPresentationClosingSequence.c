#include "types.h"

extern s32 EfxPool_StartSequence(u32, u32);

s32 EfxPool_StartUnitPresentationClosingSequence(u32 a)
{
    return EfxPool_StartSequence(a, 2);
}
