#include "types.h"

typedef struct {
    void *battleSlot;
    u8 battleSlotIndexPlusOne;
} UnitBattleBindingView;

extern void *Unit_GetProperty(void *u, u32 n);
extern void *Unit_BindBattleSlot(UnitBattleBindingView *a, void *s, u32 n);
extern void *BattleSlot_FindFreeRecord(u8 *idx);

void *Unit_InitBattleSlot(UnitBattleBindingView *unit)
{
    void *battleSlot;
    u8 slotIndex;

    if (unit == 0) return 0;
    battleSlot = Unit_GetProperty(unit, 1);
    if (battleSlot != 0) {
        return Unit_BindBattleSlot(unit, battleSlot, (u8)(unit->battleSlotIndexPlusOne - 1));
    }
    battleSlot = BattleSlot_FindFreeRecord(&slotIndex);
    return Unit_BindBattleSlot(unit, battleSlot, slotIndex);
}
