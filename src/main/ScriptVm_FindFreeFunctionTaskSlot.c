#include "types.h"
typedef struct { u32 a, b, c, d, e; } E5;
typedef struct { u8 pad[0x224]; E5 e[8]; } S;
#pragma opt_strength_reduction off
E5 *ScriptVm_FindFreeFunctionTaskSlot(S *s)
{
    u32 i = 0;
    goto cond;
body:
    if (s->e[i].c == 0) return &s->e[i];
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}
