#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct { u32 f0; u32 f4; u8 pad[0x520 - 8]; } S;
typedef struct { u8 pad[0x4774]; u32 cnt; S s[3]; } G;
extern G *data_0213050c;
void *MenuGraphics_FindUnitResourceSlot(u32 key)
{
    u32 w;
    s32 i = 0;
    goto cond;
body:
    w = data_0213050c->s[i].f4;
    if (w == key) return &data_0213050c->s[i];
    i++;
cond:
    if (i < 3) goto body;
    return 0;
}
