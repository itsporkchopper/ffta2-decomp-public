#include "types.h"
#include "map_texture_animation.h"

typedef struct { u8 p0[0xf0]; void *quadSection; } MapControlQuadSectionPrefixView;
extern MapControlQuadSectionPrefixView *gMapControl;
BOOL Map_StartTextureAnimationRange(s32 animationId, s32 firstFrameIndex, s32 lastFrameIndex)
{
    MapTextureAnimation *animationState = Map_FindTextureAnimationById(animationId);
    s32 frameCount;
    if (animationState == 0) return 0;
    if (firstFrameIndex < 0 || firstFrameIndex >= animationState->definition->frameCount) return 0;
    frameCount = animationState->definition->frameCount;
    if (lastFrameIndex == -1) {
        lastFrameIndex = (u8)(frameCount - 1);
    } else {
        if (lastFrameIndex < firstFrameIndex) return 0;
        if (lastFrameIndex < 0 || lastFrameIndex >= frameCount) return 0;
    }
    animationState->firstFrameIndex = firstFrameIndex;
    animationState->lastFrameIndex = lastFrameIndex;
    animationState->paused = 0;
    animationState->stepDelayRemaining = 0;
    animationState->frameTicksRemaining = animationState->definition->frameDurationTicks;
    Map_ApplyTextureAnimationFrame(animationState, animationState->firstFrameIndex, gMapControl->quadSection);
    return 1;
}
