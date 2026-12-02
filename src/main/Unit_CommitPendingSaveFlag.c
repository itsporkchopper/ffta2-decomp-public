#include "battle_slot.h"

extern BattleSlot *Unit_GetProperty(void *, s32);
extern void SaveData_SetFlag(u32, s32);

void Unit_CommitPendingSaveFlag(void *unit)
{
    BattleSlot *battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot == 0 || battleSlot->unk_04 == 0) return;
    SaveData_SetFlag(battleSlot->unk_04, 1);
    battleSlot->unk_04 = 0;
}
