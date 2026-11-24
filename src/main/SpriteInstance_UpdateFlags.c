#include "types.h"

void SpriteInstance_UpdateFlags(u8 *a, u32 mask, u32 val)
{
    u32 *p = (u32 *)(a + 0x10);
    u32 v = *p;
    v &= ~mask;
    v |= val;
    *p = v;
}
