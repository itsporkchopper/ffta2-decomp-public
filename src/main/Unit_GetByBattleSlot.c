#include "types.h"

extern s32 Battle_GetUnitBySlotIndex(s32 slotNumber);

s32 Unit_GetByBattleSlot(s32 battleSlot)
{
    if (battleSlot == -1) {
        return 0;
    }
    return Battle_GetUnitBySlotIndex(battleSlot);
}
