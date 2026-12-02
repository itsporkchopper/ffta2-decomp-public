#include "sprite_resource.h"

void SpriteAnim_SetLayerPaused(SpriteAnimation *animation, s32 layerIndex, s32 paused)
{
    if (paused != 0) {
        animation->layers[layerIndex].layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_PAUSED;
    } else {
        animation->layers[layerIndex].layerFlags &= ~SPRITE_ANIMATION_LAYER_FLAG_PAUSED;
    }
}
