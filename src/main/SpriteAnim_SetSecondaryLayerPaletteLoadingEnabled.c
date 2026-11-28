#include "types.h"

void SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(u8 *animation, s32 enabled)
{
    *(u32 *)(animation + 0x144) &= ~0x10000;
    if (enabled != 0) {
        *(u32 *)(animation + 0x144) |= 0x10000;
    }
}
