#include "types.h"
#include "map_texture_animation.h"
typedef struct { u8 p0[0xf0]; void *quadSection; } MapControlQuadSectionPrefixView;
extern MapControlQuadSectionPrefixView *gMapControl;
BOOL Map_ResetAndStopTextureAnimation(s32 animationId)
{
    MapTextureAnimation *animationState = Map_FindTextureAnimationById(animationId);
    if (animationState == 0) return 0;
    Map_ApplyTextureAnimationFrame(animationState, animationState->firstFrameIndex, gMapControl->quadSection);
    animationState->frameTicksRemaining = 0;
    animationState->stepDelayRemaining = 0;
    return 1;
}
