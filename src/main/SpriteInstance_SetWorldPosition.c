#include "types.h"

void SpriteInstance_SetWorldPosition(u8 *instance, u16 worldX, u16 worldHeight, u16 worldZ)
{
    *(u16 *)(instance + 0x14) = worldX;
    *(u16 *)(instance + 0x16) = worldHeight;
    *(u16 *)(instance + 0x18) = worldZ;
}
