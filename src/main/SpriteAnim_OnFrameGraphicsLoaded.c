#include "sprite_resource.h"

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

void SpriteAnim_OnFrameGraphicsLoaded(u32 completedGraphicsRequest, SpriteAnimManager *manager)
{
    s32 layerByteOffset;
    SpriteAnimation *animation;
    u32 zeroValue;
    s32 layerIndex;
    animation = manager->activeAnimations;
    zeroValue = 0;
    goto co;
bo:
    layerIndex = zeroValue;
    goto ci;
bi:
    layerByteOffset = layerIndex * sizeof(SpriteAnimationLayer);
    layerIndex++;
    if (completedGraphicsRequest == (u32)*(u8 **)((u8 *)&animation->layers->graphicsRequest + layerByteOffset)) *(u8 **)((u8 *)&animation->layers->graphicsRequest + layerByteOffset) = (u8 *)zeroValue;
ci:
    if (layerIndex < animation->layerCount) goto bi;
    animation = animation->next;
co:
    if (animation != 0) goto bo;
}
