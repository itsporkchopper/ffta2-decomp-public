#include "types.h"

void SpriteInstance_SetColor(u8 *instance, u16 color)
{
    *(u16 *)(instance + 0x44) = color;
}
