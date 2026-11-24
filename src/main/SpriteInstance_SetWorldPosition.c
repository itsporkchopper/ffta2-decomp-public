#include "types.h"

void SpriteInstance_SetWorldPosition(u8 *a, u16 b, u16 c, u16 d)
{
    *(u16 *)(a + 0x14) = b;
    *(u16 *)(a + 0x16) = c;
    *(u16 *)(a + 0x18) = d;
}
