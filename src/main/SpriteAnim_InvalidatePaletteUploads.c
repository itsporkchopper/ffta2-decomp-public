#include "sprite_resource.h"

#pragma opt_strength_reduction off
void SpriteAnim_InvalidatePaletteUploads(SpriteAnimation *animation)
{
    u32 layerIndex = 0;
    goto c;
b:
    animation->layers[layerIndex].loadedPaletteIndex = 0xff;
    layerIndex++;
c:
    if (layerIndex < SPRITE_ANIMATION_LAYER_COUNT) goto b;
    animation->flags &= ~0x2000;
}
