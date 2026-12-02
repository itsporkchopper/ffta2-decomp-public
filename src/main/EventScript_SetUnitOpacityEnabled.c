#include "battle_slot.h"
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_SetAlphaFactorByUnit();
extern void UnitActor_SetAlphaByUnit();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
void EventScript_SetUnitOpacityEnabled(u32 unit, s32 opacityEnabled, s32 useAlphaFactor)
{
    BattleSlot *battleSlot;
    if (z6(unit)) return;
    battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
    if (useAlphaFactor != 0) {
        UnitActor_SetAlphaFactorByUnit(unit, opacityEnabled != 0 ? 0x1f : 0);
        if (battleSlot == 0) return;
        if (opacityEnabled != 0) battleSlot->visibilityFlags &= ~2; else battleSlot->visibilityFlags |= 2;
    } else {
        UnitActor_SetAlphaByUnit(unit, opacityEnabled != 0 ? 0x1f : 0);
        if (battleSlot == 0) return;
        if (opacityEnabled != 0) battleSlot->visibilityFlags &= ~1; else battleSlot->visibilityFlags |= 1;
    }
}
