#include "sprite_resource.h"

s32 SpriteAnim_IsDrawable(SpriteAnimation *animation)
{
    if (animation->instances == 0) goto zero;
    if ((animation->flags & SPRITE_ANIMATION_FLAG_ENABLED) != 0) goto one;
zero:
    return 0;
one:
    return 1;
}
