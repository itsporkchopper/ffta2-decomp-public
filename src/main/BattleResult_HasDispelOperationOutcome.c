#include "types.h"

#pragma opt_strength_reduction off
u32 BattleResult_HasDispelOperationOutcome(u8 *results, s32 resultCount)
{
    s32 resultIndex = 0;
    goto cond;
body:
    if (*(u32 *)(results + resultIndex * 0x2c) & 0x400) return 1;
    resultIndex++;
cond:
    if (resultIndex < resultCount) goto body;
    return 0;
}
