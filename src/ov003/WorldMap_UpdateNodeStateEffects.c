#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u8 pad[0x18]; u32 f18; u8 pad2[0x14]; } E;
typedef struct { u8 pad0[0x44]; u32 s44; u8 pad1[4]; u32 s4c; } O;
typedef struct { u8 pad[0x204]; O *p[16]; } G0;
typedef struct { u8 pad[0x8360]; E *e; s32 n; u8 pad2[0x10]; u32 v378; } G;
extern G *gWorldMap;
extern void WorldMap_UpdateNodeStateEffect(u32 a, s32 b, s32 c, s32 *d, s32 *e);

void WorldMap_UpdateNodeStateEffects(s32 c)
{
    s32 loc[2];
    s32 i = 0;
    s32 n;
    E *e;
    loc[1] = 0;
    loc[0] = 0;
    n = gWorldMap->n;
    e = gWorldMap->e;
    goto test;
body:
    WorldMap_UpdateNodeStateEffect(e[i].f18, i, c, &loc[1], &loc[0]);
    {
        O *o = ((G0 *)gWorldMap)->p[i];
        if (o != 0) {
            o->s44 = 0x1000;
            o->s4c = gWorldMap->v378;
        }
    }
    i++;
test:
    if (i < n) goto body;
}
#pragma opt_strength_reduction reset
