#include "types.h"

typedef struct {
    void *unit;
    u8 p4[0x10];
    u32 f14;
} BattleSlotBindingView;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Unit_EncodeStorageReference(void *u);
extern void BattleSlot_UpdateDerivedProperties(BattleSlotBindingView *s);

BattleSlotBindingView *BattleSlot_InitForUnit(BattleSlotBindingView *battleSlot, void *unit)
{
    if (battleSlot == 0 || unit == 0) return 0;
    MI_CpuFill8(battleSlot, 0, 0x48);
    battleSlot->unit = unit;
    battleSlot->f14 |= Unit_EncodeStorageReference(unit);
    BattleSlot_UpdateDerivedProperties(battleSlot);
    return battleSlot;
}
