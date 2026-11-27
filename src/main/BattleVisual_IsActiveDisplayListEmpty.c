#include "types.h"
BOOL BattleVisual_IsActiveDisplayListEmpty(u8 *p)
{
    return *(u32 *)(p + 0x6ac) == 0;
}
