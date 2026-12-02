#include "battle_slot.h"

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 Unit_EncodeStorageReference(void *unit);
extern void BattleSlot_UpdateDerivedProperties(BattleSlot *battleSlot);

BattleSlot *BattleSlot_InitForUnit(BattleSlot *battleSlot, void *unit)
{
    if (battleSlot == 0 || unit == 0) return 0;
    MI_CpuFill8(battleSlot, 0, 0x48);
    battleSlot->unit = unit;
    battleSlot->flags |= Unit_EncodeStorageReference(unit);
    BattleSlot_UpdateDerivedProperties(battleSlot);
    return battleSlot;
}
