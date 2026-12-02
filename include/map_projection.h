#ifndef MAP_PROJECTION_H
#define MAP_PROJECTION_H

#include "types.h"

void Map_ProjectWorldPosition(s16 *screenXOut, s16 *screenYOut, s16 *depthOut,
    s16 worldX, s16 worldHeight, s16 worldZ);
void Map_ProjectWorldPositionVector(s16 projectedPosition[3], s16 worldPosition[3]);
void Map_TileToWorldPositionVector(s16 worldPosition[3], u8 tilePosition[3]);
void Map_WorldToTilePositionVector(u8 tilePosition[3], s16 worldPosition[3]);
void Map_ProjectTilePositionVector(s16 projectedPosition[3], u8 tilePosition[3]);
s16 Map_GetWorldPositionDepthOffset(s16 worldPosition[3]);
s32 Map_GetWorldPositionDepthOffsetThunk(s16 worldPosition[3]);
s16 Map_CalculateFlaggedNeighborDepthOffset(s32 referenceDepth, s32 tileX, s32 tileY,
    u32 flagMask, u8 *depthOffsetKindOut);
s16 Map_GetSurfaceHeightAtWorldPosition(s32 worldX, s32 worldZ);
s32 Map_GetTileSurfaceWorldPosition(s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut,
    s32 tileX, u32 tileY);
void Map_ProjectTileSurfacePosition(s16 *screenXOut, s16 *screenYOut, s16 *depthOut,
    s32 tileX, u32 tileY);
s32 Map_ProjectTileSurfacePositionUnadjustedDepth(s16 *screenXOut, s16 *screenYOut, s16 *depthOut,
    s32 tileX, u32 tileY);
void Map_ProjectTilePosition(s16 *screenXOut, s16 *screenYOut, s16 *depthOut,
    s16 tileX, s16 tileHeight, s16 tileY);

#endif
