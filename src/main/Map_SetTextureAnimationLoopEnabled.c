#include "types.h"
#include "map_texture_animation.h"

BOOL Map_SetTextureAnimationLoopEnabled(u32 animationId, s32 loopEnabled)
{
    MapTextureAnimation *animationState = Map_FindTextureAnimationById(animationId);
    if (animationState == 0) return 0;
    if (loopEnabled != 0) animationState->definition->flags |= 2; else animationState->definition->flags &= ~2;
    return 1;
}
