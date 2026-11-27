#include "types.h"
#pragma opt_strength_reduction off
s32 BattleResult_HasAnyOutcomeFlag(u8 *o, s32 n, u32 mask)
{
    s32 i = 0;
    goto cond;
body:
    if (mask & *(u32 *)(o + i * 0x2c)) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
