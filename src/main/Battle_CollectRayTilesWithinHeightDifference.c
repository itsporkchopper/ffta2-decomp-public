#include "types.h"
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Map_GetTileInfo(void *tileInfoOut, s32 tileX, s32 tileY);
extern s32 Map_GetTileHeightForMovementProfile(s32 movementProfileAddress, void *tileInfo);
extern s32 Unit_UsesThreeByThreeFootprint(s32 unit);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *tileInfo);
extern s32 Map_GetSurfaceHeightAtWorldPosition(s32 worldX, s32 worldZ);
extern s32 abs(s32 value);
extern s32 Unit_FootprintContainsTile(s32 unit, s32 footprintOriginTileX, s32 footprintOriginTileY, s32 tileX, s32 tileY);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_common_subs off
s32 Battle_CollectRayTilesWithinHeightDifference(u8 *tileCoordinatesOut, s32 unit, s32 originTileX, s32 originTileY, s8 tileStepX, s8 tileStepY, s32 maximumRayStep, s32 maximumHeightDifference, s32 referenceHeight, u8 footprintOriginTileX, u8 footprintOriginTileY) {
    u32 tileInfo[3];
    u8 mapTileDimensionsYX[2];
    s32 rayStep;
    s32 tileCount = 0;
    s32 movementProfileAddress;
    s32 candidateTileX, candidateTileY;
    s32 rayStepLimit;
    s32 footprintOriginY, footprintOriginX;
    s32 heightDifferenceLimit;
    s32 stepY, stepX;
    s32 usesThreeByThreeFootprint;
    s32 effectiveReferenceHeight;
    Map_GetTileDimensions(&mapTileDimensionsYX[1], &mapTileDimensionsYX[0]);
    movementProfileAddress = Unit_GetBattleSlotProperty(unit, 0x45);
    if (Map_GetTileInfo(tileInfo, (u8)originTileX, (u8)originTileY) == 0) return tileCount;
    effectiveReferenceHeight = referenceHeight;
    if (effectiveReferenceHeight < 0) effectiveReferenceHeight = Map_GetTileHeightForMovementProfile(movementProfileAddress, tileInfo);
    usesThreeByThreeFootprint = Unit_UsesThreeByThreeFootprint(unit);
    rayStep = 1;
    stepX = tileStepX; stepY = tileStepY; footprintOriginX = footprintOriginTileX; footprintOriginY = footprintOriginTileY; heightDifferenceLimit = maximumHeightDifference; rayStepLimit = maximumRayStep;
    goto cond;
body:
    candidateTileX = originTileX + stepX * rayStep;
    candidateTileY = originTileY + stepY * rayStep;
    if (candidateTileX < 0 || candidateTileY < 0 || !(candidateTileX < mapTileDimensionsYX[1] && candidateTileY < mapTileDimensionsYX[0])) goto done;
    if (Map_GetTileInfo(tileInfo, (u8)candidateTileX, (u8)candidateTileY) != 0) {
        if (Battle_IsTileInfoAllowedForCollection(tileInfo) != 0) {
            if (abs(effectiveReferenceHeight - Map_GetSurfaceHeightAtWorldPosition((s16)(candidateTileX * 32 + 16), (s16)(candidateTileY * 32 + 16))) <= heightDifferenceLimit) {
                if (usesThreeByThreeFootprint == 0 || Unit_FootprintContainsTile(unit, footprintOriginX, footprintOriginY, (u8)candidateTileX, (u8)candidateTileY) == 0) {
                    if (tileCoordinatesOut != 0) {
                        tileCoordinatesOut[tileCount * 2] = candidateTileX;
                        tileCoordinatesOut[tileCount * 2 + 1] = candidateTileY;
                    }
                    tileCount++;
                }
            }
        }
    }
    rayStep++;
cond:
    if (rayStep <= rayStepLimit) goto body;
done:
    return tileCount;
}
