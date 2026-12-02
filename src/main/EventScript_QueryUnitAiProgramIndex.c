#include "types.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
s32 EventScript_QueryUnitAiProgramIndex(u32 unitSelector)
{
    return Unit_GetBattleSlotProperty(Unit_ResolveSelector(unitSelector & 0xff), 0x39);
}
