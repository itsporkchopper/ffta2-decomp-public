#include "types.h"

u32 SpriteAnim_GetPaletteAddress(u8 *animation)
{
    return *(u32 *)(animation + 0x4c);
}
