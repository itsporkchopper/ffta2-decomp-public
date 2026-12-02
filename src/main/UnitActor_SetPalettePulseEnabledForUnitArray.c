#include "types.h"
extern void UnitActor_SetPalettePulseEnabledByUnit(s32 unit, s32 enabled);
#pragma opt_strength_reduction off
void UnitActor_SetPalettePulseEnabledForUnitArray(s32 *units, s32 unitCount, s32 enabled)
{
    s32 i;
    i = 0;
    goto cond;
body:
    UnitActor_SetPalettePulseEnabledByUnit(units[i], enabled);
    i++;
cond:
    if (i < unitCount) goto body;
}
