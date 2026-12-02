#include "types.h"

#pragma opt_strength_reduction off
typedef struct { u32 w0; u32 w1[9]; u32 f : 4; u32 x : 1; } E;

BOOL BattleResult_ShouldUseSelfEffectAnimationNineteen(E *self, s32 n)
{
    s32 i = 0;
    goto cond;
body:
    if (self[i].x) {
        if (self[i].w0 == 0) return 0;
        if (self[i].w0 & 1) return 1;
    }
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
