#include "types.h"
typedef struct { u32 flags; u8 pad[0x28]; } E;
#pragma opt_strength_reduction off
s32 BattleResult_HasKindFourNotificationRequest(E *e, s32 n)
{
    s32 i = 0;
    goto cond;
body:
    if (e[i].flags & 0x40000) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
