#include "unit_data.h"

extern u8 *Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);

void Unit_SetFlagCounter(s32 a, s32 flagIndex, u8 counterValue)
{
    UnitFlagRecord *unitFlags = SystemData_GetUnitFlagRecord(flagIndex);
    u8 *p = Unit_GetBattleSlotProperty(a, 0x40);
    p[unitFlags->counterIndex] = counterValue;
}
