#include "types.h"

u32 SpriteAnim_GetPaletteAddress(u8 *o)
{
    return *(u32 *)(o + 0x4c);
}
