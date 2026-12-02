#include "map_projection.h"


void Map_ProjectTileSurfacePosition(s16 *screenXOut, s16 *screenYOut, s16 *depthOut,
    s32 tileX, u32 tileY)
{
    s16 x, y, z;
    s16 worldPosition[3];
#ifdef __MWERKS__
    /* ARM9 reads the low byte of the incoming Y word. */
    u8 tileYByte = *(const u8 *)&tileY;
#else
    u8 tileYByte = (u8)tileY;
#endif
    Map_GetTileSurfaceWorldPosition(&x, &y, &z, tileX, tileYByte);
    worldPosition[0] = x;
    worldPosition[1] = y;
    worldPosition[2] = z;
    Map_ProjectWorldPosition(screenXOut, screenYOut, depthOut, x, y, z);
    if (depthOut == 0) return;
    *depthOut += Map_GetWorldPositionDepthOffsetThunk(worldPosition);
}
