#include "types.h"

extern BOOL SpriteAnim_ArePaletteUpdatesEnabled(void *o);

BOOL SpriteAnim_SetPaletteUpdatesEnabled(u8 *o, s32 f)
{
    BOOL r = SpriteAnim_ArePaletteUpdatesEnabled(o);
    if (f != 0) {
        *(u32 *)(o + 0x144) &= ~0x20000;
    } else {
        *(u32 *)(o + 0x144) |= 0x20000;
    }
    return r;
}
