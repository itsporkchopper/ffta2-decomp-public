#include "sprite_resource.h"

void SpriteAnim_SetFogEnabled(SpriteAnimation *animation, s32 enabled)
{
    u32 *animationFlags = &animation->flags;
    if (enabled != 0) {
        *animationFlags |= SPRITE_ANIMATION_FLAG_FOG;
    } else {
        *animationFlags &= ~SPRITE_ANIMATION_FLAG_FOG;
    }
}
