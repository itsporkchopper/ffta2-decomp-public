#include "types.h"
extern s32 Unit_CalculateAbilityCost(u32 a, u32 b);

#pragma opt_strength_reduction off
s32 Unit_GetMaximumListedAbilityCost(u32 a, u8 *s)
{
    s32 i, m, r;
    i = m = 0;
    goto cond;
body:
    r = Unit_CalculateAbilityCost(a, *(u16 *)(s + i * 0x1c + 0x18));
    if (m < r) m = r;
    i++;
cond:
    if (i < *(s16 *)(s + 6)) goto body;
    return m;
}
