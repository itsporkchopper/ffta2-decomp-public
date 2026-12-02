#include "sprite_resource.h"

void SpriteAnim_SetLayerPaletteOffset(SpriteAnimation *animation, s32 layerIndex, u8 paletteIndexOffset)
{
    animation->layers[layerIndex].paletteIndexOffset = paletteIndexOffset;
    animation->layers[layerIndex].loadedPaletteIndex = 0xff;
}
