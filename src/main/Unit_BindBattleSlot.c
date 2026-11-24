#include "types.h"

typedef struct {
    void *battleSlot;
    u8 battleSlotIndexPlusOne;
} UnitBattleBindingView;

extern void *BattleSlot_InitForUnit(void *s, UnitBattleBindingView *a);

void *Unit_BindBattleSlot(UnitBattleBindingView *unit, void *battleSlot, u32 slotIndex)
{
    if (battleSlot == 0 || slotIndex >= 0x12) return 0;
    unit->battleSlotIndexPlusOne = slotIndex + 1;
    unit->battleSlot = battleSlot;
    return BattleSlot_InitForUnit(battleSlot, unit);
}
