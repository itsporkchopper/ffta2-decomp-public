#include "types.h"

void SpriteAnim_SetLayerPaletteOffset(u8 *animation, s32 layerIndex, u8 paletteIndexOffset)
{
    u8 *e = animation + layerIndex * 0x44;
    e[0x5b] = paletteIndexOffset;
    e[0x5a] = 0xff;
}
