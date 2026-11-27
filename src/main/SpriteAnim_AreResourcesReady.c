#include "types.h"

s32 SpriteAnim_AreResourcesReady(u8 *a)
{
    return (*(u32 *)(a + 0x144) & 0x1000) != 0;
}
