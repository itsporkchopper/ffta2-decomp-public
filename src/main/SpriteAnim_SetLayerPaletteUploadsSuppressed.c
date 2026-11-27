#include "types.h"

typedef struct { u8 b[0x44]; } E;

void SpriteAnim_SetLayerPaletteUploadsSuppressed(u8 *g, s32 i, s32 f)
{
    if (f != 0) {
        *(u16 *)(&((E *)(g + 0x66))[i]) |= 0x20;
    } else {
        *(u16 *)(&((E *)(g + 0x66))[i]) &= ~0x20;
    }
}
