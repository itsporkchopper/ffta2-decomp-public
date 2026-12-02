#include "types.h"
BOOL BattleVisual_IsActiveDisplayListEmpty(u8 *displayContext)
{
    return *(u32 *)(displayContext + 0x6ac) == 0;
}
