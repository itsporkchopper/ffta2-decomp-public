#include "types.h"
s32 SpriteInstance_ForceProjectedDepthTo3968(u8 *s)
{
    *(u16 *)(s + 0x24) = 0xf80;
    return 1;
}
