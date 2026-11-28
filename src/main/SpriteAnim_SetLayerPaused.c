#include "types.h"

typedef struct { u8 b[0x44]; } E;

void SpriteAnim_SetLayerPaused(u8 *animation, s32 layerIndex, s32 paused)
{
    if (paused != 0) {
        *(u16 *)(&((E *)(animation + 0x66))[layerIndex]) |= 1;
    } else {
        *(u16 *)(&((E *)(animation + 0x66))[layerIndex]) &= ~1;
    }
}
