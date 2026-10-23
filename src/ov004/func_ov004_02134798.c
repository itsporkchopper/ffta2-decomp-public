#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;
typedef struct { u8 pad[0x118]; } E;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
s32 func_ov004_02134798(s32 a)
{
    u8 *g;
    s32 i = 0;
    goto cond;
body:
    g = data_ov004_0213e0c8.q;
    if (a == *(s8 *)((u8 *)&((E *)g)[i] + 0x127)) goto out;
    i++;
cond:
    if (i < 6) goto body;
out:
    return i;
}
#pragma opt_strength_reduction reset
