#include "battle_slot.h"
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_LockAlphaFactorByUnit();
extern void UnitActor_UnlockAlphaFactorByUnit();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
void EventScript_SetUnitAlphaFactorLocked(u32 unit, s32 locked)
{
    BattleSlot *battleSlot;
    if (z6(unit)) return;
    battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
    if (battleSlot == 0) return;
    if (locked != 0) {
        battleSlot->visibilityFlags |= 4;
        UnitActor_LockAlphaFactorByUnit(unit);
    } else {
        battleSlot->visibilityFlags &= ~4;
        UnitActor_UnlockAlphaFactorByUnit(unit);
    }
}
