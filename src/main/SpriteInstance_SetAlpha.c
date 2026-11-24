#include "types.h"

void SpriteInstance_SetAlpha(u8 *a, u32 v)
{
    if (v > 0x1f) {
        v = 0x1f;
    }
    a[0x3e] = v;
}
