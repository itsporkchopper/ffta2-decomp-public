#include "types.h"
s32 SpriteResource_GetAnimationTableStride(s16 *animationTable)
{
    return animationTable[1] + 1;
}
