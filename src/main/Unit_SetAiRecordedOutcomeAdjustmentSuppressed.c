#include "battle_slot.h"
extern BattleSlot *Unit_GetProperty(u32 unit, u32 propertyId);
void Unit_SetAiRecordedOutcomeAdjustmentSuppressed(u32 unit, s32 suppressed)
{
    BattleSlot *battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot == 0)
        return;
    battleSlot->recordedOutcomeBytes[3] &= ~0x20;
    if (suppressed != 0)
        battleSlot->recordedOutcomeBytes[3] |= 0x20;
}
