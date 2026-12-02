#include "map_texture_animation.h"
void Map_StepTextureAnimation(MapTextureAnimation *animationState, void *quadSection)
{
    u32 nextFrameIndex;
    s32 skipAdvance;
    if (animationState->paused != 0) return;
    if (animationState->stepDelayRemaining != 0) {
        animationState->stepDelayRemaining--;
        return;
    }
    if (animationState->frameTicksRemaining == 0) return;
    animationState->frameTicksRemaining--;
    if (animationState->frameTicksRemaining != 0) return;
    skipAdvance = 0;
    if (animationState->currentFrameIndex == animationState->lastFrameIndex) {
        if (animationState->definition->flags & MAP_TEXTURE_ANIMATION_FLAG_LOOP) nextFrameIndex = animationState->firstFrameIndex;
        else skipAdvance = 1;
    } else {
        nextFrameIndex = (u8)(animationState->currentFrameIndex + 1);
    }
    if (skipAdvance != 0) return;
    Map_ApplyTextureAnimationFrame(animationState, nextFrameIndex, quadSection);
    animationState->frameTicksRemaining = animationState->definition->frameDurationTicks;
}
