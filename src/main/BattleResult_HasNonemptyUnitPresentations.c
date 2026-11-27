#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 pad[0x1a]; u8 n : 4; } H;
s32 BattleResult_HasNonemptyUnitPresentations(H *p)
{
    volatile H *o = (volatile H *)p;
    s32 i = 0;
    goto cond;
body:
    if ((*(u16 *)((u8 *)p + i * 0x38 + 0x64) & 0x80) == 0) return 1;
    i++;
cond:
    if (i < o->n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
