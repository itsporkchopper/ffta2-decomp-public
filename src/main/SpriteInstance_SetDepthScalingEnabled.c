#include "types.h"
#include "sprite_instance.h"

void SpriteInstance_SetDepthScalingEnabled(SpriteInstance *spriteInstance, s32 enabled)
{
    spriteInstance->depthScalingFlags = spriteInstance->depthScalingFlags & ~1;
    if (enabled == 0) {
        spriteInstance->depthScalingFlags = spriteInstance->depthScalingFlags | 1;
    }
}
