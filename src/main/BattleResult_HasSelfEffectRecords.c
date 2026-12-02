#include "types.h"

#pragma opt_strength_reduction off
typedef struct { u32 w0[10]; u32 f : 4; u32 x : 1; } E;

BOOL BattleResult_HasSelfEffectRecords(E *self, s32 n)
{
    s32 i = 0;
    goto cond;
body:
    if (self[i].x) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
