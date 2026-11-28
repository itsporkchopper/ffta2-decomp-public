#include "types.h"

typedef struct {
    u8 pad[0x144];
    u32 flags;
    u8 pad2[0x154 - 0x148];
} SpriteAnimationPoolSlotView;

#pragma opt_strength_reduction off
SpriteAnimationPoolSlotView *SpriteAnim_FindFree(SpriteAnimationPoolSlotView *animations)
{
    u32 animationIndex = 0;
    goto c;
b:
    if ((animations[animationIndex].flags & 0x8000) == 0) {
        return &animations[animationIndex];
    }
    animationIndex++;
c:
    if (animationIndex < 0x48) goto b;
    return 0;
}
