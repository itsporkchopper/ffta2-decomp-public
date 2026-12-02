#include "unit.h"

extern void *BattleSlot_InitForUnit(void *battleSlot, Unit *unit);

void *Unit_BindBattleSlot(Unit *unit, void *battleSlot, u32 slotIndex)
{
    if (battleSlot == 0 || slotIndex >= 0x12) return 0;
    unit->battleSlotNumber = slotIndex + 1;
    unit->battleSlot = battleSlot;
    return BattleSlot_InitForUnit(battleSlot, unit);
}
