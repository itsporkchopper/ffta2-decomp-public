#include "types.h"

#pragma opt_strength_reduction off
u32 BattleResult_HasDispelOperationOutcome(u8 *a, s32 n)
{
    s32 i = 0;
    goto cond;
body:
    if (*(u32 *)(a + i * 0x2c) & 0x400) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
