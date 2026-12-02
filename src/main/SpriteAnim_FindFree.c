#include "sprite_resource.h"

#pragma opt_strength_reduction off
SpriteAnimation *SpriteAnim_FindFree(SpriteAnimation *animations)
{
    u32 animationIndex = 0;
    goto c;
b:
    if ((animations[animationIndex].flags & SPRITE_ANIMATION_FLAG_IN_USE) == 0) {
        return &animations[animationIndex];
    }
    animationIndex++;
c:
    if (animationIndex < SPRITE_ANIMATION_POOL_COUNT) goto b;
    return 0;
}
