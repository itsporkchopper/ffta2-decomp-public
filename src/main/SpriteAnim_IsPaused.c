#include "sprite_resource.h"

static inline BOOL t(u32 *p)
{
    return (*p & SPRITE_ANIMATION_FLAG_PAUSED) != 0;
}

BOOL SpriteAnim_IsPaused(SpriteAnimation *animation)
{
    return t(&animation->flags);
}
