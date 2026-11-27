#include "types.h"
extern void Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, u32 d, u32 e);
u32 Map_ClassifyTileHeightDifference(u32 a, u32 b, u32 c, u32 d)
{
    s16 p[6];
    s32 r;
    Map_GetTileSurfaceWorldPosition(&p[5], &p[4], &p[3], a, b);
    Map_GetTileSurfaceWorldPosition(&p[2], &p[1], &p[0], c, d);
    r = p[1] - p[4];
    if (r > 0x10) return 0;
    if (r < -0x10) return 2;
    return 1;
}
