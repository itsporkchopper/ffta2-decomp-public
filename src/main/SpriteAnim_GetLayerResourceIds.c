#include "sprite_resource.h"
#pragma opt_propagation off

void SpriteAnim_GetLayerResourceIds(SpriteAnimation *animation, s32 layerIndex, u16 *resourceIdOut, u16 *animationIdOut)
{
    u16 *overrideResourceIds = &animation->layers[0].overrideResourceId;
    u16 resourceId = *(u16 *)((u8 *)overrideResourceIds + layerIndex * sizeof(SpriteAnimationLayer));
    if (resourceId == 0xffff) {
        *resourceIdOut = animation->resourceId;
        *animationIdOut = animation->animationId;
        return;
    }
    *resourceIdOut = resourceId;
    *animationIdOut = animation->layers[layerIndex].overrideAnimationId;
}
