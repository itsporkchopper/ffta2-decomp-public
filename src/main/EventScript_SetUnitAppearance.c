#include "battle_slot.h"
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_SetColorByUnit();
extern void UnitActor_SetAlphaByUnit();
extern void UnitActor_BlendPaletteByUnit();
void EventScript_SetUnitAppearance(u32 unit, s32 appearanceKind, u32 appearanceValue)
{
    BattleSlot *battleSlot;
    if (unit == 0) return;
    switch (appearanceKind) {
    case 0:
        UnitActor_SetColorByUnit(unit, (u16)(appearanceValue | (appearanceValue << 5) | (appearanceValue << 10)));
        break;
    case 1:
        if (appearanceValue > 0x1f) appearanceValue = 0x1f;
        UnitActor_SetAlphaByUnit(unit, appearanceValue);
        battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
        if (appearanceValue != 0) battleSlot->visibilityFlags &= ~1; else battleSlot->visibilityFlags |= 1;
        break;
    case 2:
        UnitActor_BlendPaletteByUnit(unit, 0, 0x7fff, appearanceValue);
        break;
    }
}
