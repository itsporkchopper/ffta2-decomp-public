#include "types.h"
extern u8 *data_ov003_0213f0a0;
#pragma opt_loop_invariants off
u32 func_ov003_0213dfd0(s32 v)
{
    s32 i = 0;
    u8 *s = data_ov003_0213f0a0;
    goto cond;
body:
    if (v == *(s8 *)(s + i + 0x8474)) {
        return 0;
    }
    i++;
cond:
    if (i < *(s32 *)(s + 0x8874)) goto body;
    return 1;
}
