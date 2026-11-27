#include "types.h"

void SpriteAnim_SetFogEnabled(u8 *o, s32 f)
{
    u32 *p = (u32 *)(o + 0x144);
    if (f != 0) {
        *p |= 0x40000;
    } else {
        *p &= ~0x40000;
    }
}
