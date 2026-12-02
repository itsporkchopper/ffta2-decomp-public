#include "sprite_resource.h"

void SpriteAnim_SetLayerPaletteAddress(SpriteAnimManager *manager, SpriteAnimation *animation, s32 layerIndex, u32 paletteAddress)
{
    if (animation->layers[layerIndex].paletteSource != 0) {
        animation->layers[layerIndex].paletteSource = 0;
        manager->freePalette((void *)animation->layers[layerIndex].paletteAddress);
    }
    animation->layers[layerIndex].paletteAddress = paletteAddress;
}
