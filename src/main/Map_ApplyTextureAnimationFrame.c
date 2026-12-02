#include "map_texture_animation.h"
void Map_ApplyTextureAnimationFrame(MapTextureAnimation *animationState, u32 frameIndex, MapLayerQuadSection *quadSection)
{
    s32 recordIndex = 0;
    MapTextureAnimationRecord *animationRecord = (MapTextureAnimationRecord *)((u8 *)animationState->definition + animationState->definition->recordsOffset);
    goto cond;
body:
    Map_ApplyTextureAnimationCoordinates(animationRecord, frameIndex, quadSection);
    animationState = animationState;
    recordIndex++;
    animationRecord = (MapTextureAnimationRecord *)((u8 *)animationRecord + animationState->definition->recordStride);
cond:
    if (recordIndex < animationState->definition->recordCount) goto body;
    animationState->currentFrameIndex = frameIndex;
}
