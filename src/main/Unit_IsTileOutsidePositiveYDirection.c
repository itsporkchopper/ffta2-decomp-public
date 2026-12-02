#include "types.h"

extern u32 Unit_GetBattleSlotProperty(void *, s32);
extern s32 Dir_FromDelta(s8, s8);

BOOL Unit_IsTileOutsidePositiveYDirection(void *unit, s32 tileX, s32 tileY)
{
    u8 x = Unit_GetBattleSlotProperty(unit, 0x2e);
    u8 y = Unit_GetBattleSlotProperty(unit, 0x2f);
    return Dir_FromDelta(tileX - x, tileY - y) != 0;
}
