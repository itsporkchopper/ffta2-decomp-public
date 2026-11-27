#include "types.h"
extern u32 SystemData_GetReactionAbilityFlagConstraints(u32);
extern u32 Unit_GetProperty(u32, u32);
extern u32 BitArray_Test(u32, u32);
extern void BitArray_Set(u32, u32, u32);
#pragma opt_strength_reduction off
void Unit_ClearFlagsBlockedByReactionAbility(u32 a, u32 b)
{
    u32 r5, r6;
    s32 i;
    r6 = SystemData_GetReactionAbilityFlagConstraints(b);
    r5 = Unit_GetProperty(a, 0x27);
    i = 0;
    goto cond;
body:
    if (BitArray_Test(r6, i * 2 + 1) != 0) {
        BitArray_Set(r5, i, 0);
    }
    i++;
cond:
    if (i < 0x49) goto body;
}
