#include "battle_slot.h"
extern BattleSlot *Unit_GetProperty(u32 unit, u32 propertyId);
void Battle_SetUnitReadinessToOneHundred(u32 unit)
{
    Unit_GetProperty(unit, 1)->readiness = 0x64;
}
