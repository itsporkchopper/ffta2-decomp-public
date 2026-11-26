#include "types.h"
extern u8 *gGraphicsTransferState;
#pragma opt_loop_invariants off
BOOL GraphicsTransferQueue_IsWithinByteBudget(u32 add)
{
    u8 *p = gGraphicsTransferState;
    s32 i;
    u32 sum;
    s32 idx;
    sum = 0;
    if (p == 0) return 1;
    i = sum;
    idx = p[0x100d];
    goto cond;
body:
    sum += *(u32 *)(p + idx * 16 + 0x810);
    idx = (u8)((idx + 1) % p[0x100c]);
    i++;
cond:
    if (i < p[0x100f]) goto body;
    return sum + add <= 0xbc98;
}
