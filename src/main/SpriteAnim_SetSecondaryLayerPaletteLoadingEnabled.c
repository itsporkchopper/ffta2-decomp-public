#include "types.h"

void SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(u8 *o, s32 f)
{
    *(u32 *)(o + 0x144) &= ~0x10000;
    if (f != 0) {
        *(u32 *)(o + 0x144) |= 0x10000;
    }
}
