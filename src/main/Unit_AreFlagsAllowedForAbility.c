#include "types.h"
#pragma opt_strength_reduction off
extern u32 SystemData_GetReactionAbilityFlagConstraints(u32 k);
extern s32 BitArray_Test(u32 a, s32 k);
BOOL Unit_AreFlagsAllowedForAbility(u32 a, u32 b)
{
    u32 c = SystemData_GetReactionAbilityFlagConstraints(b);
    s32 i;
    s32 x;
    i = 0;
    goto cond;
body:
    x = BitArray_Test(a, i);
    if (BitArray_Test(c, i * 2) == 0) {
        if (x != 0) return 0;
    }
    i++;
cond:
    if (i < 0x49) goto body;
    return 1;
}
