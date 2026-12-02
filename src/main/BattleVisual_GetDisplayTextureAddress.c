#include "types.h"
u32 BattleVisual_GetDisplayTextureAddress(u8 *displayInstance)
{
    return *(u32 *)(displayInstance + 0x10);
}
