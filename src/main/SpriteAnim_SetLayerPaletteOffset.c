#include "types.h"

void SpriteAnim_SetLayerPaletteOffset(u8 *p, s32 i, u8 v)
{
    u8 *e = p + i * 0x44;
    e[0x5b] = v;
    e[0x5a] = 0xff;
}
