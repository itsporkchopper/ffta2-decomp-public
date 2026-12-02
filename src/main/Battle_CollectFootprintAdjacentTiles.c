#include "types.h"
extern s32 Unit_UsesThreeByThreeFootprint(s32 unit);
extern s32 Battle_CollectFilteredDiamondTiles(u8 *tilePairsOut, s32 unit, s32 radiusTiles, s32 heightDifferenceLimit, s32 centerTileX, s32 centerTileY, s32 includeFootprintTiles, s32 mapObjectPlacementTargeting);
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern s32 Map_GetTileInfo(void *tileInfoOut, s32 tileX, s32 tileY);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Map_GetTileHeightForMovementProfile(s32 movementProfile, void *tileInfo);
extern BOOL Battle_TestAndStoreHeightLimitedTile(u8 *tilePairOut, s32 tileX, s32 tileY, s32 mapWidthTiles, s32 mapHeightTiles, s32 heightDifferenceLimit, s32 referenceHeight);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 Battle_CollectFootprintAdjacentTiles(u8 *tilePairsOut, s32 unit, s32 centerTileX, s32 centerTileY, s32 heightDifferenceLimit) {
    u32 centerTileInfo[3];
    u8 mapTileDimensionsHeightWidth[2];
    s32 perimeterOffset;
    s32 acceptedTileCount;
    s32 referenceHeight;
    s32 z;
    s32 candidateTileY;
    s32 candidateTileX;
    if (Unit_UsesThreeByThreeFootprint(unit) == 0) {
        return Battle_CollectFilteredDiamondTiles(tilePairsOut, unit, 1, heightDifferenceLimit, centerTileX, centerTileY, 0, 0);
    }
    Map_GetTileDimensions(&mapTileDimensionsHeightWidth[1], &mapTileDimensionsHeightWidth[0]);
    if (Map_GetTileInfo(centerTileInfo, centerTileX, centerTileY) == 0) return 0;
    referenceHeight = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(unit, 0x45), centerTileInfo);
    z = acceptedTileCount = 0;
    perimeterOffset = -1;
    goto c1;
b1:
    if (Battle_TestAndStoreHeightLimitedTile(tilePairsOut == 0 ? z : tilePairsOut + acceptedTileCount * 2, centerTileX + perimeterOffset, centerTileY + 2, mapTileDimensionsHeightWidth[1], mapTileDimensionsHeightWidth[0], heightDifferenceLimit, referenceHeight) != 0) acceptedTileCount++;
    perimeterOffset++;
c1:
    if (perimeterOffset < 2) goto b1;
    perimeterOffset = -1;
    goto c2;
b2:
    candidateTileY = centerTileY - perimeterOffset;
    if (Battle_TestAndStoreHeightLimitedTile(tilePairsOut == 0 ? 0 : tilePairsOut + acceptedTileCount * 2, centerTileX + 2, candidateTileY, mapTileDimensionsHeightWidth[1], mapTileDimensionsHeightWidth[0], heightDifferenceLimit, referenceHeight) != 0) acceptedTileCount++;
    perimeterOffset++;
c2:
    if (perimeterOffset < 2) goto b2;
    perimeterOffset = -1;
    goto c3;
b3:
    candidateTileY = centerTileY - 2;
    candidateTileX = centerTileX - perimeterOffset;
    if (Battle_TestAndStoreHeightLimitedTile(tilePairsOut == 0 ? 0 : tilePairsOut + acceptedTileCount * 2, candidateTileX, candidateTileY, mapTileDimensionsHeightWidth[1], mapTileDimensionsHeightWidth[0], heightDifferenceLimit, referenceHeight) != 0) acceptedTileCount++;
    perimeterOffset++;
c3:
    if (perimeterOffset < 2) goto b3;
    perimeterOffset = -1;
    goto c4;
b4:
    candidateTileX = centerTileX - 2;
    candidateTileY = centerTileY - perimeterOffset;
    if (Battle_TestAndStoreHeightLimitedTile(tilePairsOut == 0 ? 0 : tilePairsOut + acceptedTileCount * 2, candidateTileX, candidateTileY, mapTileDimensionsHeightWidth[1], mapTileDimensionsHeightWidth[0], heightDifferenceLimit, referenceHeight) != 0) acceptedTileCount++;
    perimeterOffset++;
c4:
    if (perimeterOffset < 2) goto b4;
    return acceptedTileCount;
}
