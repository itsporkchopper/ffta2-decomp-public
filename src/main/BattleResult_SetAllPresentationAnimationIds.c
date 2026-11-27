#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 pad[0x1a]; u8 n : 4; } H;
void BattleResult_SetAllPresentationAnimationIds(H *o, u16 v)
{
    s32 i = 0;
    goto cond;
body:
    *(u16 *)((u8 *)o + i * 0x38 + 0x6a) = v;
    i++;
cond:
    if (i < o->n) goto body;
}
#pragma opt_strength_reduction reset
