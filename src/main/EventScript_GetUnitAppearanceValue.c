#include "types.h"
extern u32 UnitActor_GetColorByUnit(u32 unit);
extern u32 UnitActor_GetAlphaByUnit(u32 unit);
u32 EventScript_GetUnitAppearanceValue(u32 unit, s32 appearanceKind)
{
    if (unit == 0) return 0;
    switch (appearanceKind) {
    case 0: return UnitActor_GetColorByUnit(unit) & 0x1f;
    case 1: return UnitActor_GetAlphaByUnit(unit);
    default: return 0;
    }
}
