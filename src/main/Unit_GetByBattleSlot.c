#include "types.h"

extern s32 Battle_GetUnitBySlotIndex(s32 a);

s32 Unit_GetByBattleSlot(s32 a)
{
    if (a == -1) {
        return 0;
    }
    return Battle_GetUnitBySlotIndex(a);
}
