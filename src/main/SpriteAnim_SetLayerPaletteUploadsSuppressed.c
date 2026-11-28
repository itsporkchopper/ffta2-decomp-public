#include "types.h"

typedef struct { u8 b[0x44]; } E;

void SpriteAnim_SetLayerPaletteUploadsSuppressed(u8 *animation, s32 layerIndex, s32 suppressed)
{
    if (suppressed != 0) {
        *(u16 *)(&((E *)(animation + 0x66))[layerIndex]) |= 0x20;
    } else {
        *(u16 *)(&((E *)(animation + 0x66))[layerIndex]) &= ~0x20;
    }
}
