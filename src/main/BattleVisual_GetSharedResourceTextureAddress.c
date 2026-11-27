#include "types.h"
extern u8 *List_FindByKey(u32, u32);
u32 BattleVisual_GetSharedResourceTextureAddress(u8 *p)
{
    u8 *q = *(u8 **)(p + 0x1c);
    return *(u32 *)(List_FindByKey(*(u32 *)(q + 0x6b8), 0x54) + 0x10);
}
