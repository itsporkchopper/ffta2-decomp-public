#include "types.h"

extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);

s32 Unit_GetBaseReadinessIncrement(s32 a)
{
    if (Unit_GetBattleSlotProperty(a, 0x33) == 0) return 0;
    return (s16)Unit_GetBattleSlotProperty(a, 0x33);
}
