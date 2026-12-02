#include "map_projection.h"
typedef struct { u16 h0; u16 b0 : 2; u16 f2 : 1; u16 f3 : 1; u16 f4 : 1; u16 f5 : 1; u16 rest : 10; u32 w; } MapTileCellView;
typedef struct { u8 pad[0xf4]; void *tileDataSection; } MapTileDataSectionPrefixView;
extern MapTileDataSectionPrefixView *gMapControl;
extern MapTileCellView *Map_GetCell(void *, u32, u32);
typedef struct {
    u8 tilePosition[3];
    u8 pad;
    s16 projectedPosition[4];
} MapTileProjectionWorkspace;
s16 Map_CalculateFlaggedNeighborDepthOffset(s32 referenceDepth, s32 tileX, s32 tileY, u32 flagMask, u8 *depthOffsetKindOut)
{
    MapTileProjectionWorkspace neighborTile;
    MapTileCellView *mapCell;
    s32 useNextTileY, depthOffsetKind1, depthOffsetKind2;
    *depthOffsetKindOut = 0;
    mapCell = Map_GetCell(gMapControl->tileDataSection, tileX, tileY);
    if (mapCell == 0) return 0;
    useNextTileY = 0;
    depthOffsetKind1 = 0;
    if (flagMask & 1) {
        if (mapCell->f2) { depthOffsetKind1 = 1; useNextTileY = depthOffsetKind1; }
    }
    if (flagMask & 2) {
        if (mapCell->f3) depthOffsetKind1 = 1;
    }
    depthOffsetKind2 = 0;
    if (flagMask & 1) {
        if (mapCell->f4) { depthOffsetKind2 = 1; useNextTileY = depthOffsetKind2; }
    }
    if (flagMask & 2) {
        if (mapCell->f5) depthOffsetKind2 = 1;
    }
    if (depthOffsetKind1 == 0 && depthOffsetKind2 == 0) return 0;
    neighborTile.tilePosition[0] = tileX;
    neighborTile.tilePosition[2] = tileY;
    if (useNextTileY != 0) {
        neighborTile.tilePosition[2] = (tileY & 0xff) + 1;
    } else {
        neighborTile.tilePosition[0] = (tileX & 0xff) + 1;
    }
    neighborTile.tilePosition[1] = *(u8 *)Map_GetCell(gMapControl->tileDataSection, neighborTile.tilePosition[0], neighborTile.tilePosition[2]);
    Map_ProjectTilePositionVector(neighborTile.projectedPosition, neighborTile.tilePosition);
    neighborTile.projectedPosition[2] -= 0x18;
    if (depthOffsetKind1 != 0) {
        neighborTile.projectedPosition[2] -= 0xe;
        *depthOffsetKindOut = 1;
    } else {
        neighborTile.projectedPosition[2] += 7;
        *depthOffsetKindOut = 2;
    }
    return neighborTile.projectedPosition[2] - referenceDepth;
}
