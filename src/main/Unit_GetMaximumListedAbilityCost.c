#include "types.h"
extern s32 Unit_CalculateAbilityCost(u32 unit, u32 abilityId);

#pragma opt_strength_reduction off
s32 Unit_GetMaximumListedAbilityCost(u32 a, u8 *abilityList)
{
    s32 i, m, r;
    i = m = 0;
    goto cond;
body:
    r = Unit_CalculateAbilityCost(a, *(u16 *)(abilityList + i * 0x1c + 0x18));
    if (m < r) m = r;
    i++;
cond:
    if (i < *(s16 *)(abilityList + 6)) goto body;
    return m;
}
