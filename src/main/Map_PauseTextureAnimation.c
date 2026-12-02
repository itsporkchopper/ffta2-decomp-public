#include "types.h"
#include "map_texture_animation.h"
BOOL Map_PauseTextureAnimation(s32 animationId)
{
    MapTextureAnimation *animationState = Map_FindTextureAnimationById(animationId);
    if (animationState == 0) return 0;
    animationState->paused = -1;
    return 1;
}
