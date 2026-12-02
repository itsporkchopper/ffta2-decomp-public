#include "battle_slot.h"
extern BattleSlot *Unit_GetProperty(u32 unit, u32 propertyId);
void Unit_RecordElixirAbilityUse(u32 unit, u32 abilityId)
{
    BattleSlot *battleSlot = Unit_GetProperty(unit, 1);
    if (abilityId != 5)
        return;
    if (battleSlot != 0)
        battleSlot->recordedOutcomeBytes[3] |= 1;
}
