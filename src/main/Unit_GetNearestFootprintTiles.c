#include "types.h"
typedef struct { u8 a, b; } P;
typedef struct { P y; u8 pad1[0x10]; P x; u8 pad2[0x10]; } L;
extern u32 Unit_GetFootprintTiles(P *, u32, u32, u32);
extern void Dir_SortPositionsByManhattanDistance(P *, u32, P *);
void Unit_GetNearestFootprintTiles(u32 a, u32 b, P *c, P *d, P *e, P *f)
{
    L l;
    u32 r = Unit_GetFootprintTiles(&l.x, a, c->a, c->b);
    u32 s = Unit_GetFootprintTiles(&l.y, b, d->a, d->b);
    Dir_SortPositionsByManhattanDistance(&l.x, r, d);
    Dir_SortPositionsByManhattanDistance(&l.y, s, c);
    *e = l.x;
    *f = l.y;
}
