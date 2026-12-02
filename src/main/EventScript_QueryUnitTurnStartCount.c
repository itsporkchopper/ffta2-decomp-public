#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);

s32 EventScript_QueryUnitTurnStartCount(u32 unitSelector)
{
    return Unit_GetBattleSlotProperty(Unit_ResolveSelector(unitSelector & 0xff), 0x31);
}
