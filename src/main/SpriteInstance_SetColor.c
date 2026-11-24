#include "types.h"

void SpriteInstance_SetColor(u8 *a, u16 v)
{
    *(u16 *)(a + 0x44) = v;
}
