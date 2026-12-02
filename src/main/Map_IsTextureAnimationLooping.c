#include "types.h"
#include "map_texture_animation.h"

BOOL Map_IsTextureAnimationLooping(u32 animationId)
{
    MapTextureAnimation *animationState = Map_FindTextureAnimationById(animationId);
    if (animationState == 0) return 0;
    return (animationState->definition->flags & MAP_TEXTURE_ANIMATION_FLAG_LOOP) != 0;
}
