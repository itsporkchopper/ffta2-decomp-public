#include "types.h"

extern s8 *Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Unit_TestFlag(s32 unit, s32 k);

s32 Unit_GetFlagCounterIfSet(s32 a, s32 flagIndex, s32 counterIndex)
{
    s8 *p = Unit_GetBattleSlotProperty(a, 0x40);
    if (Unit_TestFlag(a, flagIndex) != 0) return p[counterIndex];
    return 0;
}
