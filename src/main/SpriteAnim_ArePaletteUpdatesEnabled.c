#include "types.h"

BOOL SpriteAnim_ArePaletteUpdatesEnabled(u8 *o)
{
    return (*(u32 *)(o + 0x144) & 0x20000) == 0;
}
