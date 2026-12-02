#include "sprite_resource.h"

extern BOOL SpriteAnim_ArePaletteUpdatesEnabled(SpriteAnimation *animation);

BOOL SpriteAnim_SetPaletteUpdatesEnabled(SpriteAnimation *animation, s32 enabled)
{
    BOOL previouslyEnabled = SpriteAnim_ArePaletteUpdatesEnabled(animation);
    if (enabled != 0) {
        animation->flags &= ~SPRITE_ANIMATION_FLAG_NO_PALETTE_UPDATES;
    } else {
        animation->flags |= SPRITE_ANIMATION_FLAG_NO_PALETTE_UPDATES;
    }
    return previouslyEnabled;
}
