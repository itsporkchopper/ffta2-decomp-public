#include "types.h"

typedef struct { s32 f0, f4, f8, fc, f10; } E;
typedef struct { u8 pad[0x670]; E e[3]; } S;

#pragma opt_strength_reduction off
E *BattleVisual_FindUnusedDisplayResourceSlot(S *s)
{
    u32 i = 0;
    goto cond;
body:
    if (s->e[i].f8 <= 0) return &s->e[i];
    i++;
cond:
    if (i < 3) goto body;
    return 0;
}
