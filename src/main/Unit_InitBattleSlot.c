#include "unit.h"

extern void *Unit_GetProperty(void *unit, u32 propertyId);
extern void *Unit_BindBattleSlot(Unit *unit, void *battleSlot, u32 slotIndex);
extern void *BattleSlot_FindFreeRecord(u8 *slotIndexOut);

void *Unit_InitBattleSlot(Unit *unit)
{
    void *battleSlot;
    u8 slotIndex;

    if (unit == 0) return 0;
    battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot != 0) {
        return Unit_BindBattleSlot(unit, battleSlot, (u8)(unit->battleSlotNumber - 1));
    }
    battleSlot = BattleSlot_FindFreeRecord(&slotIndex);
    return Unit_BindBattleSlot(unit, battleSlot, slotIndex);
}
