#include "map_projection.h"
s32 Map_ProjectTileSurfacePositionUnadjustedDepth(s16 *screenXOut, s16 *screenYOut,
    s16 *depthOut, s32 tileX, u32 tileY)
{
    s16 x, y, z;
#ifdef __MWERKS__
    /* ARM9 reads the low byte of the incoming Y word. */
    u8 tileYByte = *(const u8 *)&tileY;
#else
    u8 tileYByte = (u8)tileY;
#endif
    s32 terrainResult = Map_GetTileSurfaceWorldPosition(&x, &y, &z, tileX, tileYByte);
    Map_ProjectWorldPosition(screenXOut, screenYOut, depthOut, x, y, z);
    return terrainResult;
}
