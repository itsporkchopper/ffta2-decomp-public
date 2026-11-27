#include "types.h"
extern s32 Map_GetTileSurfaceWorldPosition(s16 *, s16 *, s16 *, s32, u8);
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s16, s16, s16);
s32 Map_ProjectTileSurfacePositionUnadjustedDepth(s16 *a, s16 *b, s16 *c, s32 d, u8 g)
{
    s16 x, y, z;
    s32 r = Map_GetTileSurfaceWorldPosition(&x, &y, &z, d, g);
    Map_ProjectWorldPosition(a, b, c, x, y, z);
    return r;
}
