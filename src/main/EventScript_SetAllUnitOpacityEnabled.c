#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_SetAlphaFactorByUnit();
extern void UnitActor_SetAlphaByUnit();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
void EventScript_SetAllUnitOpacityEnabled(s32 opacityEnabled, s32 useAlphaFactor)
{
    BattleSlot *battleSlot;
    u32 unit;
    s32 i;
    battleSlot = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (!z6(unit)) {
        if (useAlphaFactor != 0) {
            UnitActor_SetAlphaFactorByUnit(unit, opacityEnabled != 0 ? 0x1f : 0);
            if (opacityEnabled != 0) battleSlot->visibilityFlags &= ~2; else battleSlot->visibilityFlags |= 2;
        } else {
            UnitActor_SetAlphaByUnit(unit, opacityEnabled != 0 ? 0x1f : 0);
            if (opacityEnabled != 0) battleSlot->visibilityFlags &= ~1; else battleSlot->visibilityFlags |= 1;
        }
    }
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}
