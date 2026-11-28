#include "types.h"

extern BOOL SpriteAnim_ArePaletteUpdatesEnabled(void *animation);

BOOL SpriteAnim_SetPaletteUpdatesEnabled(u8 *animation, s32 enabled)
{
    BOOL previouslyEnabled = SpriteAnim_ArePaletteUpdatesEnabled(animation);
    if (enabled != 0) {
        *(u32 *)(animation + 0x144) &= ~0x20000;
    } else {
        *(u32 *)(animation + 0x144) |= 0x20000;
    }
    return previouslyEnabled;
}
