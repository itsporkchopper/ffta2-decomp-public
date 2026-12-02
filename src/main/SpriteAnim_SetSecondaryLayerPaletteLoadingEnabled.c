#include "sprite_resource.h"

void SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(SpriteAnimation *animation, s32 enabled)
{
    animation->flags &= ~SPRITE_ANIMATION_FLAG_LAYER_PALETTES;
    if (enabled != 0) {
        animation->flags |= SPRITE_ANIMATION_FLAG_LAYER_PALETTES;
    }
}
