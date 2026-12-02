#include "types.h"
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern s32 Map_GetTileInfo(void *tileInfoOut, s32 x, s32 y);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Map_GetTileHeightForMovementProfile(s32 movementProfile, void *tileInfo);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern BOOL Battle_TestAndStoreHeightLimitedTile(u8 *tilePairOut, s32 x, s32 y, s32 mapWidthTiles, s32 mapHeightTiles, s32 heightDifferenceLimit, s32 referenceHeight);

const s8 gBattleNegativeYDirectionalTileOffsets[8] = { 0, -1, 0, -2, 1, -2, -1, -2 };
const s8 gBattlePositiveXDirectionalTileOffsets[8] = { 1, 0, 2, 0, 2, 1, 2, -1 };
const s8 gBattleNegativeXDirectionalTileOffsets[8] = { -1, 0, -2, 0, -2, -1, -2, 1 };
const s8 gBattlePositiveYDirectionalTileOffsets[8] = { 0, 1, 0, 2, -1, 2, 1, 2 };

const s8 *gBattleDirectionalTileOffsetTables[4] = {
    gBattlePositiveYDirectionalTileOffsets,
    gBattleNegativeXDirectionalTileOffsets,
    gBattlePositiveXDirectionalTileOffsets,
    gBattleNegativeYDirectionalTileOffsets,
};

#pragma opt_strength_reduction off
s32 Battle_CollectDirectionalOffsetTiles(u8 *tilePairsOut, s32 unit, s32 originTileX, s32 originTileY, s8 directionTileX, s8 directionTileY, s32 heightDifferenceLimit) {
    u32 originTileInfo[3];
    u8 mapTileDimensionsHeightWidth[2];
    s32 referenceHeight;
    u32 i;
    s32 acceptedTileCount;
    const s8 *directionalOffsets;
    s32 dx, dy;
    s32 k;
    const s8 *p;
    if (Map_GetTileInfo(originTileInfo, originTileX, originTileY) == 0) return 0;
    referenceHeight = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(unit, 0x45), originTileInfo);
    directionalOffsets = gBattleDirectionalTileOffsetTables[Dir_FromDelta((s8)(directionTileX - originTileX), (s8)(directionTileY - originTileY))];
    Map_GetTileDimensions(&mapTileDimensionsHeightWidth[1], &mapTileDimensionsHeightWidth[0]);
    acceptedTileCount = 0;
    i = 0;
    goto cond;
body:
    k = i << 1;
    dx = directionalOffsets[k];
    dy = (directionalOffsets + i * 2)[1];
    if (Battle_TestAndStoreHeightLimitedTile(tilePairsOut == 0 ? 0 : tilePairsOut + acceptedTileCount * 2, originTileX + dx, originTileY + dy, mapTileDimensionsHeightWidth[1], mapTileDimensionsHeightWidth[0], heightDifferenceLimit, referenceHeight) != 0) acceptedTileCount++;
    i++;
cond:
    if (i < 4) goto body;
    return acceptedTileCount;
}
