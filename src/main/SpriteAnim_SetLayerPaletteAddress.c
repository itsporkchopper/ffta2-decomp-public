#include "types.h"

typedef void (*Fn)(u32);

void SpriteAnim_SetLayerPaletteAddress(u8 *g, u8 *o, s32 i, u32 v)
{
    s32 off = i * 0x44;
    u8 *p = o + 0x50;
    if (*(u32 *)(p + off) != 0) {
        *(u32 *)(p + off) = 0;
        (*(Fn *)(g + 0x5fc4))(*(u32 *)(o + off + 0x4c));
    }
    *(u32 *)(o + off + 0x4c) = v;
}
