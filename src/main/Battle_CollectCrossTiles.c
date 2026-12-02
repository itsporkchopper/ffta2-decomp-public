#include "types.h"
extern s32 Battle_CollectBidirectionalLineTiles(u8 *tilePairsOut, s32 unit, s32 sourceTileX, s32 sourceTileY, s32 dx, s32 dy, s32 maximumRayStep, s32 maximumHeightDifference);
s32 Battle_CollectCrossTiles(u8 *tilePairsOut, s32 unit, s32 sourceTileX, s32 sourceTileY, s32 maximumRayStep, s32 maximumHeightDifference) {
    s32 firstLineTileCount;
    firstLineTileCount = Battle_CollectBidirectionalLineTiles(tilePairsOut, unit, sourceTileX, sourceTileY, 1, 0, maximumRayStep, maximumHeightDifference);
    return firstLineTileCount + Battle_CollectBidirectionalLineTiles(tilePairsOut == 0 ? 0 : tilePairsOut + firstLineTileCount * 2, unit, sourceTileX, sourceTileY, 0, 1, maximumRayStep, maximumHeightDifference);
}
