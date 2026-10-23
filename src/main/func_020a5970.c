#include "types.h"
typedef struct { u32 f0; u32 f4; u8 pad[0x520 - 8]; } S;
typedef struct { u8 pad[0x4774]; u32 cnt; S s[3]; } G;
extern G *data_0213050c;
#pragma opt_strength_reduction off
void *func_020a5970(u32 key)
{
    G *g = data_0213050c;
    s32 i = 0;
    goto cond;
body:
    if (key == g->s[i].f4) return &g->s[i];
    i++;
cond:
    if (i < 3) goto body;
    return 0;
}
