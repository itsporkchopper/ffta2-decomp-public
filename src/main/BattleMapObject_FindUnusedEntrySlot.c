#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10; } E;
#pragma opt_strength_reduction off
E *BattleMapObject_FindUnusedEntrySlot(E *t)
{
    u32 i = 0;
    goto cond;
body:
    if (t[i].f8 == 0) return &t[i];
    i++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
