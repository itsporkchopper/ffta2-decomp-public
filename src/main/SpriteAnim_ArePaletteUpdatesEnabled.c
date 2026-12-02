#include "sprite_resource.h"

BOOL SpriteAnim_ArePaletteUpdatesEnabled(SpriteAnimation *animation)
{
    return (animation->flags & SPRITE_ANIMATION_FLAG_NO_PALETTE_UPDATES) == 0;
}
