#include "types.h"

extern u32 Unit_GetBattleSlotProperty(void *, s32);
extern s32 Dir_FromDelta(s8, s8);

BOOL Unit_IsTileOutsidePositiveYDirection(void *a, s32 b, s32 c)
{
    u8 x = Unit_GetBattleSlotProperty(a, 0x2e);
    u8 y = Unit_GetBattleSlotProperty(a, 0x2f);
    return Dir_FromDelta(b - x, c - y) != 0;
}
