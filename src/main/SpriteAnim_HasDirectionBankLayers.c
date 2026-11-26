#include "types.h"
u32 SpriteAnim_HasDirectionBankLayers(u8 *o, u32 k)
{
    u8 w = k & 1;
    u32 *p = (u32 *)(o + w * 16);
    u32 i = 0;
    for (;;) {
        if (i >= 4) return 0;
        if (p[4 + i] != 0xffffffff) return 1;
        i++;
    }
    return 0;
}
