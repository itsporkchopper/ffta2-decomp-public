#include "types.h"
#include "map_projection.h"
u32 Map_ClassifyTileHeightDifference(u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY)
{
    s16 p[6];
    s32 r;
    Map_GetTileSurfaceWorldPosition(&p[5], &p[4], &p[3], sourceTileX, sourceTileY);
    Map_GetTileSurfaceWorldPosition(&p[2], &p[1], &p[0], targetTileX, targetTileY);
    r = p[1] - p[4];
    if (r > 0x10) return 0;
    if (r < -0x10) return 2;
    return 1;
}
