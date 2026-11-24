#include "types.h"

void SpriteInstance_SetScale(u8 *a, u32 b, u32 c)
{
    *(u32 *)(a + 0x30) = b;
    *(u32 *)(a + 0x34) = c;
}
