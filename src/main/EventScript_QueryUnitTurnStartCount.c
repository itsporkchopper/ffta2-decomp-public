#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);

s32 EventScript_QueryUnitTurnStartCount(u32 a)
{
    return Unit_GetBattleSlotProperty(Unit_ResolveSelector(a & 0xff), 0x31);
}
