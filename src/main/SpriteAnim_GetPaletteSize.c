#include "types.h"

u32 SpriteAnim_GetPaletteSize(u32 paletteSizeCode)
{
    switch (paletteSizeCode) {
    case 0:
        return 0x40;
    case 1:
        return 0x10;
    case 2:
        return 0x100;
    default:
        return 0x40;
    }
}
