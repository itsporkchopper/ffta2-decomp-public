#include "types.h"
#include "map_texture_animation.h"
BOOL Map_IsTextureAnimationDoneOrMissing(s32 animationId)
{
    MapTextureAnimation *h = Map_FindTextureAnimationById(animationId);
    if (h == 0) return 1;
    return h->frameTicksRemaining == 0;
}
