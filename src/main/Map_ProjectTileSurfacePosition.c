#include "types.h"

typedef struct { s16 a, b, c; } V3;

extern void Map_GetTileSurfaceWorldPosition(s16 *, s16 *, s16 *, s32, s32);
extern void Map_ProjectWorldPosition(s32, s32, s16 *, s32, s32, s32);
extern s32 Map_GetWorldPositionDepthOffsetThunk(V3 *);

void Map_ProjectTileSurfacePosition(s32 a, s32 b, s16 *c, s32 d, u8 e)
{
    s16 x, y, z;
    V3 v;
    Map_GetTileSurfaceWorldPosition(&x, &y, &z, d, e);
    v.a = x;
    v.b = y;
    v.c = z;
    Map_ProjectWorldPosition(a, b, c, x, y, z);
    if (c == 0) return;
    *c += Map_GetWorldPositionDepthOffsetThunk(&v);
}
