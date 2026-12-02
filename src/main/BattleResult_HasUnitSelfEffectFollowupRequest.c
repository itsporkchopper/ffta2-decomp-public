#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u32 pad[10]; u32 lo : 6; u32 f : 1; } E;
s32 BattleResult_HasUnitSelfEffectFollowupRequest(E *self, s32 n)
{
    s32 i = 0;
    goto cond;
body:
    if (self[i].f) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
