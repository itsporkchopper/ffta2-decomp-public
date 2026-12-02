#include "sprite_resource.h"

void SpriteAnim_SetLayerPaletteUploadsSuppressed(SpriteAnimation *animation, s32 layerIndex, s32 suppressed)
{
    if (suppressed != 0) {
        animation->layers[layerIndex].layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_NO_PALETTE_UPLOADS;
    } else {
        animation->layers[layerIndex].layerFlags &= ~SPRITE_ANIMATION_LAYER_FLAG_NO_PALETTE_UPLOADS;
    }
}
