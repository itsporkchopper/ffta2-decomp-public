#include "sprite_resource.h"

static inline BOOL t(u32 *p)
{
    return (*p & SPRITE_ANIMATION_FLAG_LOOPING) != 0;
}

BOOL SpriteAnim_IsLooping(SpriteAnimation *animation)
{
    return t(&animation->flags);
}
