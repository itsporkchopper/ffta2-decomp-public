#include "types.h"

u32 SpriteAnim_ResolveDirectionBank(u8 *o, u32 k)
{
    u32 *p;
    u32 w;
    u32 i = 0;
    w = k & 1;
    p = (u32 *)(o + w * 16);
    for (;;) {
        if (i >= 4) {
            w = 0;
            break;
        }
        if (p[4 + i] != 0xffffffff) break;
        i++;
    }
    return w;
}
