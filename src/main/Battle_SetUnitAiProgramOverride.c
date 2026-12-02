#include "battle_slot.h"

extern void *Unit_GetProperty(void *, s32);

static inline BOOL z(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

void Battle_SetUnitAiProgramOverride(void *unit, u8 aiOverrideArgument1, u8 aiOverrideArgument2)
{
    BattleSlot *battleSlot;
    if (unit == 0) return;
    if (unit != 0) {
        if (z(unit)) return;
    }
    battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot == 0) return;
    battleSlot->recordedOutcomeBytes[1] = aiOverrideArgument1;
    battleSlot->recordedOutcomeBytes[2] = aiOverrideArgument2;
    if (battleSlot->aiProgramIndex != 0x27) {
        battleSlot->aiProgramIndex = 0x25;
    }
}
