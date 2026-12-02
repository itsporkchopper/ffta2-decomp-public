#include "types.h"
#include "map_texture_animation.h"
BOOL Map_ResumeTextureAnimation(s32 animationId)
{
    MapTextureAnimation *animationState = Map_FindTextureAnimationById(animationId);
    if (animationState == 0) return 0;
    animationState->paused = 0;
    return 1;
}
