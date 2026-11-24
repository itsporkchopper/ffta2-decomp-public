#include "types.h"
extern u32 UnitActor_GetColorByUnit();
extern u32 UnitActor_GetAlphaByUnit();
u32 EventScript_GetUnitAppearanceValue(u32 a, s32 b)
{
    if (a == 0) return 0;
    switch (b) {
    case 0: return UnitActor_GetColorByUnit() & 0x1f;
    case 1: return UnitActor_GetAlphaByUnit();
    default: return 0;
    }
}
