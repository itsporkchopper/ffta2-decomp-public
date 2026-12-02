#include "types.h"
extern s32 Battle_CollectFilteredDiamondTiles(s32 tilePairsOut, s32 unit, s32 range, s32 heightDifferenceLimit, s32 centerTileX, s32 centerTileY, s32 includeFootprintTiles, s32 mapObjectPlacementTargeting);
s32 Battle_CollectRadiusSixteenDiamondTiles(s32 unit, s32 centerTileX, s32 centerTileY, s32 tilePairsOut) {
    return Battle_CollectFilteredDiamondTiles(tilePairsOut, unit, 0x10, 0xff0, centerTileX, centerTileY, 0, 0);
}
