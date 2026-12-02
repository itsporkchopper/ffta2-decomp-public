#include "battle_slot.h"
extern BattleSlot *Unit_GetProperty(u32 unit, u32 propertyId);
void Unit_RecordAiFilterModeOneReclassificationBlock(u32 unit)
{
    BattleSlot *battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot != 0)
        battleSlot->recordedOutcomeBytes[3] |= 0x2;
}
