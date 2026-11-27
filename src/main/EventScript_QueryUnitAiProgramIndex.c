#include "types.h"
extern s32 Unit_ResolveSelector(u32 a);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
s32 EventScript_QueryUnitAiProgramIndex(u32 a)
{
    return Unit_GetBattleSlotProperty(Unit_ResolveSelector(a & 0xff), 0x39);
}
