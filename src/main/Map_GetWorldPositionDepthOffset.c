#include "map_projection.h"
typedef struct {
    u8 diagonalNeighborKind, tileYNeighborKind, tileXNeighborKind, centerKind;
    s16 tileCenterWorldPosition[3];
    u8 tileCoordinates[4];
    s16 projectedPosition[3];
} DepthOffsetWorkspace;
extern s32 Map_IsTileDataReady(void);

s16 Map_GetWorldPositionDepthOffset(s16 worldPosition[3])
{
    DepthOffsetWorkspace workspace;
    s32 centerDepthOffset;
    s32 tileXNeighborOffset;
    s32 tileYNeighborOffset;
    s32 usesNextTileY;
    s32 usesPrevTileX;
    s32 usesNextTileX;
    s32 usesPrevTileY;
    s32 diagonalOffset;
    s32 sawKind1;
    s32 sawKind2;
    sawKind1 = 0;
    sawKind2 = 0;
    usesNextTileY = 0; usesPrevTileX = 0; usesNextTileX = 0; usesPrevTileY = 0;
    if (Map_IsTileDataReady() == 0) return usesPrevTileY;
    Map_ProjectWorldPositionVector(workspace.projectedPosition, worldPosition);
    Map_WorldToTilePositionVector(workspace.tileCoordinates, worldPosition);
    Map_TileToWorldPositionVector(workspace.tileCenterWorldPosition, workspace.tileCoordinates);
    centerDepthOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], workspace.tileCoordinates[0], workspace.tileCoordinates[2], 3, &workspace.centerKind);
    switch (workspace.centerKind) { case 1: sawKind1 = 1; break; case 2: sawKind2 = 1; }

    tileXNeighborOffset = 0;
    workspace.tileXNeighborKind = 0;
    if (worldPosition[0] - workspace.tileCenterWorldPosition[0] > 8) {
        tileXNeighborOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], (u8)(workspace.tileCoordinates[0] + 1), workspace.tileCoordinates[2], 3, &workspace.tileXNeighborKind);
        usesNextTileX = 1;
    } else if (worldPosition[0] - workspace.tileCenterWorldPosition[0] < tileXNeighborOffset - 8) {
        tileXNeighborOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], (u8)(workspace.tileCoordinates[0] - 1), workspace.tileCoordinates[2], 3, &workspace.tileXNeighborKind);
        usesPrevTileX = 1;
    }
    switch (workspace.tileXNeighborKind) { case 1: sawKind1 = 1; break; case 2: sawKind2 = 1; }

    tileYNeighborOffset = 0;
    workspace.tileYNeighborKind = 0;
    if (worldPosition[2] - workspace.tileCenterWorldPosition[2] > 8) {
        tileYNeighborOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], workspace.tileCoordinates[0], (u8)(workspace.tileCoordinates[2] + 1), 3, &workspace.tileYNeighborKind);
        usesNextTileY = 1;
    } else if (worldPosition[2] - workspace.tileCenterWorldPosition[2] < tileYNeighborOffset - 8) {
        tileYNeighborOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], workspace.tileCoordinates[0], (u8)(workspace.tileCoordinates[2] - 1), 3, &workspace.tileYNeighborKind);
        usesPrevTileY = 1;
    }
    switch (workspace.tileYNeighborKind) { case 1: sawKind1 = 1; break; case 2: sawKind2 = 1; }

    diagonalOffset = 0;
    workspace.diagonalNeighborKind = 0;
    if ((usesNextTileY != 0 || usesPrevTileY != 0) && (usesNextTileX != 0 || usesPrevTileX != 0)) {
        if (usesNextTileY != 0 && usesPrevTileX != 0) {
            diagonalOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], (u8)(workspace.tileCoordinates[0] - 1), (u8)(workspace.tileCoordinates[2] + 1), 3, &workspace.diagonalNeighborKind);
        } else if (usesPrevTileX != 0 && usesPrevTileY != 0) {
            diagonalOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], (u8)(workspace.tileCoordinates[0] - 1), (u8)(workspace.tileCoordinates[2] - 1), 3, &workspace.diagonalNeighborKind);
        } else if (usesPrevTileY != 0 && usesNextTileX != 0) {
            diagonalOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], (u8)(workspace.tileCoordinates[0] + 1), (u8)(workspace.tileCoordinates[2] - 1), 3, &workspace.diagonalNeighborKind);
        } else if (usesNextTileX != 0 && usesNextTileY != 0) {
            diagonalOffset = Map_CalculateFlaggedNeighborDepthOffset(workspace.projectedPosition[2], (u8)(workspace.tileCoordinates[0] + 1), (u8)(workspace.tileCoordinates[2] + 1), 3, &workspace.diagonalNeighborKind);
        }
        switch (workspace.diagonalNeighborKind) { case 1: sawKind1 = 1; break; case 2: sawKind2 = 1; }
    }
    if (sawKind1 == 0 && sawKind2 == 0) return 0;
    if (centerDepthOffset == 0) {
        if (tileXNeighborOffset != 0) centerDepthOffset = tileXNeighborOffset;
        else if (tileYNeighborOffset != 0) centerDepthOffset = tileYNeighborOffset;
        else centerDepthOffset = diagonalOffset;
    }
    if (sawKind1 != 0) {
        if (tileXNeighborOffset != 0 && tileXNeighborOffset < centerDepthOffset) centerDepthOffset = tileXNeighborOffset;
        if (tileYNeighborOffset != 0 && tileYNeighborOffset < centerDepthOffset) centerDepthOffset = tileYNeighborOffset;
        if (diagonalOffset != 0 && diagonalOffset < centerDepthOffset) centerDepthOffset = diagonalOffset;
    } else {
        if (tileXNeighborOffset != 0 && tileXNeighborOffset > centerDepthOffset) centerDepthOffset = tileXNeighborOffset;
        if (tileYNeighborOffset != 0 && tileYNeighborOffset > centerDepthOffset) centerDepthOffset = tileYNeighborOffset;
        if (diagonalOffset != 0 && diagonalOffset > centerDepthOffset) centerDepthOffset = diagonalOffset;
    }
    return centerDepthOffset;
}
