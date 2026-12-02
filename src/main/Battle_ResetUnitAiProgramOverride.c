#include "battle_slot.h"

extern BattleSlot *Unit_GetProperty(void *, s32);

void Battle_ResetUnitAiProgramOverride(void *unit)
{
    BattleSlot *battleSlot = Unit_GetProperty(unit, 1);
    battleSlot->recordedOutcomeBytes[1] = 0;
    battleSlot->recordedOutcomeBytes[2] = 0;
    battleSlot->aiProgramIndex = 0xff;
}
