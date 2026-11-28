#include "types.h"
extern u8 *Unit_GetProperty(u32 unit, u32 propertyId);
void Unit_RecordAbilityFiveOutcome(u32 unit, u32 abilityId)
{
    u8 *battleSlot = Unit_GetProperty(unit, 1);
    if (abilityId != 5)
        return;
    if (battleSlot != 0)
        battleSlot[0x3f] |= 1;
}
