#include "sprite_resource.h"

s32 SpriteAnim_AreResourcesReady(SpriteAnimation *animation)
{
    return (animation->flags & SPRITE_ANIMATION_FLAG_RESOURCES_READY) != 0;
}
