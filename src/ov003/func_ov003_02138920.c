#include "types.h"

typedef struct { u8 pad0[2]; s16 v; u8 pad[0x2c]; } E;
typedef struct { u8 pad[0x8000]; u8 pad2[0x360]; E *e; s32 n; } G;
extern G *data_ov003_0213f0a0;

#pragma opt_strength_reduction off
BOOL func_ov003_02138920(void)
{
    G *g = data_ov003_0213f0a0;
    s32 i = 0;
    goto test;
body:
    if (g->e[i].v != 0) {
        return 0;
    }
    i++;
test:
    if (i < g->n) goto body;
    return 1;
}
#pragma opt_strength_reduction reset
