#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
typedef struct {
    u32 unit;
    u8 centerTileX;
    u8 centerTileY;
    s16 centerTileHeight;
    u8 range;
    u8 mapObjectPlacementTargeting : 1;
    u8 includeFootprintTiles : 1;
    u8 mapWidthTiles;
    u8 mapHeightTiles;
    s32 heightDifferenceLimit;
} DiamondTileFilter;
typedef struct { u8 x, y; } TilePair;
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern s32 Map_GetTileInfo(void *out, s32 x, s32 y);
extern void *Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 Map_GetTileHeightForMovementProfile(void *movementProfile, void *tileInfo);
extern s32 Map_GetTileInfoSurfaceHeight(void *tileInfo);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern BOOL Battle_IsDiamondTileCandidateAllowed(DiamondTileFilter *filter, s16 x, s16 y);
s32 Battle_CollectFilteredDiamondTiles(TilePair *tilePairsOut, s32 unit, s32 range, s32 heightDifferenceLimit, s16 centerTileX, s16 centerTileY, u32 includeFootprintTiles, u32 mapObjectPlacementTargeting) {
    u8 tileInfo[12];
    s32 tileX;
    DiamondTileFilter tileFilter;
    u8 mapWidthTiles;
    s32 tileY;
    s32 centerTileHeight;
    s32 tileCount = 0;
    s32 ringDistance;
    u8 mapHeightTiles;
    s32 k;
    Map_GetTileDimensions(&mapWidthTiles, &mapHeightTiles);
    if (Map_GetTileInfo(tileInfo, centerTileX, centerTileY) == 0) return tileCount;
    if (unit != 0) centerTileHeight = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(unit, 0x45), tileInfo);
    else centerTileHeight = Map_GetTileInfoSurfaceHeight(tileInfo);
    MI_CpuFill8(&tileFilter, 0, 0x10);
    tileFilter.unit = unit;
    tileFilter.mapWidthTiles = mapWidthTiles;
    tileFilter.centerTileX = centerTileX;
    tileFilter.includeFootprintTiles = (u8)includeFootprintTiles;
    tileFilter.centerTileY = centerTileY;
    tileFilter.unit = unit;
    tileFilter.mapHeightTiles = mapHeightTiles;
    tileFilter.centerTileHeight = centerTileHeight;
    tileFilter.mapObjectPlacementTargeting = (u8)mapObjectPlacementTargeting;
    tileFilter.range = range;
    tileFilter.heightDifferenceLimit = heightDifferenceLimit;
    if (Battle_IsDiamondTileCandidateAllowed(&tileFilter, centerTileX, centerTileY)) {
        if (tilePairsOut != 0) {
            tilePairsOut[tileCount].x = centerTileX;
            tilePairsOut[tileCount].y = centerTileY;
        }
        tileCount++;
    }
    ringDistance = 1;
    goto oc;
ob:
        k = 0;
        goto c1;
    b1:
        tileX = centerTileX + (k - ringDistance);
        tileY = centerTileY - k;
        if (Battle_IsDiamondTileCandidateAllowed(&tileFilter, tileX, tileY)) {
            if (tilePairsOut != 0) { tilePairsOut[tileCount].x = tileX; tilePairsOut[tileCount].y = tileY; }
            tileCount++;
        }
        k++;
    c1:
        if (k <= ringDistance) goto b1;
        k = 1;
        goto c2;
    b2:
        tileX = centerTileX + k;
        tileY = centerTileY + (k - ringDistance);
        if (Battle_IsDiamondTileCandidateAllowed(&tileFilter, tileX, tileY)) {
            if (tilePairsOut != 0) { tilePairsOut[tileCount].x = tileX; tilePairsOut[tileCount].y = tileY; }
            tileCount++;
        }
        k++;
    c2:
        if (k <= ringDistance) goto b2;
        k = 1;
        goto c3;
    b3:
        tileX = centerTileX + (ringDistance - k);
        tileY = centerTileY + k;
        if (Battle_IsDiamondTileCandidateAllowed(&tileFilter, tileX, tileY)) {
            if (tilePairsOut != 0) { tilePairsOut[tileCount].x = tileX; tilePairsOut[tileCount].y = tileY; }
            tileCount++;
        }
        k++;
    c3:
        if (k <= ringDistance) goto b3;
        k = 1;
        goto c4;
    b4:
        tileX = centerTileX - k;
        tileY = centerTileY + (ringDistance - k);
        if (Battle_IsDiamondTileCandidateAllowed(&tileFilter, tileX, tileY)) {
            if (tilePairsOut != 0) { tilePairsOut[tileCount].x = tileX; tilePairsOut[tileCount].y = tileY; }
            tileCount++;
        }
        k++;
    c4:
        if (k < ringDistance) goto b4;
        ringDistance++;
oc:
    if (ringDistance <= range) goto ob;
    return tileCount;
}
