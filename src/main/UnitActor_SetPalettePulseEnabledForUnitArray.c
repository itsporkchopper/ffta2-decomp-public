#include "types.h"
extern void UnitActor_SetPalettePulseEnabledByUnit(s32 a, s32 b);
#pragma opt_strength_reduction off
void UnitActor_SetPalettePulseEnabledForUnitArray(s32 *a, s32 n, s32 v)
{
    s32 i;
    i = 0;
    goto cond;
body:
    UnitActor_SetPalettePulseEnabledByUnit(a[i], v);
    i++;
cond:
    if (i < n) goto body;
}
