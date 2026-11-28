#include "types.h"

void SpriteAnim_SetFogEnabled(u8 *animation, s32 enabled)
{
    u32 *animationFlags = (u32 *)(animation + 0x144);
    if (enabled != 0) {
        *animationFlags |= 0x40000;
    } else {
        *animationFlags &= ~0x40000;
    }
}
