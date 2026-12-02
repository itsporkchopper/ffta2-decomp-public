#include "sprite_resource.h"

void SpriteAnim_SetPaused(SpriteAnimation *animation, s32 paused)
{
    animation->flags = animation->flags & ~SPRITE_ANIMATION_FLAG_PAUSED;
    if (paused != 0) {
        animation->flags = animation->flags | SPRITE_ANIMATION_FLAG_PAUSED;
    }
}
