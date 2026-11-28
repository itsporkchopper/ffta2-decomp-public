#include "types.h"

typedef void (*SpriteAnimPaletteRangeFreeCallback)(u32);

void SpriteAnim_SetLayerPaletteAddress(u8 *manager, u8 *animation, s32 layerIndex, u32 paletteAddress)
{
    s32 layerByteOffset = layerIndex * 0x44;
    u8 *paletteSourceBase = animation + 0x50;
    if (*(u32 *)(paletteSourceBase + layerByteOffset) != 0) {
        *(u32 *)(paletteSourceBase + layerByteOffset) = 0;
        (*(SpriteAnimPaletteRangeFreeCallback *)(manager + 0x5fc4))(*(u32 *)(animation + layerByteOffset + 0x4c));
    }
    *(u32 *)(animation + layerByteOffset + 0x4c) = paletteAddress;
}
