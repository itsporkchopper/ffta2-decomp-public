#include "types.h"
extern s32 Battle_CollectRayTilesWithinHeightDifference(u8 *tileCoordinatesOut, s32 unit, s32 originTileX, s32 originTileY, s8 tileStepX, s8 tileStepY, s32 maximumRayStep, s32 maximumHeightDifference, s32 referenceHeight, s32 footprintOriginTileX, s32 footprintOriginTileY);
s32 Battle_CollectBidirectionalLineTiles(u8 *tilePairsOut, s32 unit, s32 sourceTileX, s32 sourceTileY, s8 dx, s8 dy, s32 maximumRayStep, s32 maximumHeightDifference) {
    s32 firstRayTileCount;
    firstRayTileCount = Battle_CollectRayTilesWithinHeightDifference(tilePairsOut, unit, (s8)sourceTileX, (s8)sourceTileY, dx, dy, maximumRayStep, maximumHeightDifference, -1, sourceTileX, sourceTileY);
    return firstRayTileCount + Battle_CollectRayTilesWithinHeightDifference(tilePairsOut == 0 ? 0 : tilePairsOut + firstRayTileCount * 2, unit, (s8)sourceTileX, (s8)sourceTileY, -dx, -dy, maximumRayStep, maximumHeightDifference, -1, sourceTileX, sourceTileY);
}
