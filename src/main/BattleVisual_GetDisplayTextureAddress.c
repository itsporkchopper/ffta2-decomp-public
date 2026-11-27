#include "types.h"
u32 BattleVisual_GetDisplayTextureAddress(u8 *p)
{
    return *(u32 *)(p + 0x10);
}
