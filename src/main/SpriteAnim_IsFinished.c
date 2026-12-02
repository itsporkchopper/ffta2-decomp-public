#include "sprite_resource.h"

static inline BOOL t(u32 *p)
{
    return (*p & SPRITE_ANIMATION_FLAG_FINISHED) != 0;
}

BOOL SpriteAnim_IsFinished(SpriteAnimation *animation)
{
    return t(&animation->flags);
}
