#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { s16 x, y; } P;
typedef struct { u16 a; s16 b; s32 x; s32 y; s32 z; } Q;
typedef struct { u8 pad[0xd8]; u8 *p; u8 pad2[0x1bc - 0xdc]; Q *q; } G;
extern G *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];

void WorldMap_ResetCursorToArea(u32 a, u32 idx)
{
    P *t;
    G *g;
    s32 k;
    Q *q;
    s32 zero;
    g = gWorldMap;
    zero = 0;
    t = (P *)(g->p + 8);
    k = gWorldMapAreaPointIndices[idx];
    q = g->q;
    q->b = zero;
    q->x = t[k].x << 12;
    q->y = t[k].y << 12;
    q->z = zero;
}
