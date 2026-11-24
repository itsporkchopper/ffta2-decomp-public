#include "types.h"

void SpriteInstance_SetScale(u8 *instance, u32 scaleX, u32 scaleY)
{
    *(u32 *)(instance + 0x30) = scaleX;
    *(u32 *)(instance + 0x34) = scaleY;
}
