#include "types.h"

// linker-alias: gBattleDirectionalSweepOffsetTail gBattleDirectionalSweepFirstXOffset 1 .rodata
const s8 gBattleDirectionalSweepFirstXOffset[8] = { 0, 1, -1, 0, 1, 0, 0, -1 };
extern const s8 gBattleDirectionalSweepOffsetTail[];

#pragma push
extern s32 Battle_CollectDirectionalOffsetTiles(u8 *out, s32 ptr, s32 x, s32 y, s8 directionTileX, s8 directionTileY, s32 thr);
#pragma opt_strength_reduction off
#pragma opt_propagation off
s32 Battle_CollectAllDirectionalOffsetTiles(u8 *tilePairsOut, s32 unit, s32 originTileX, s32 originTileY, s32 heightDifferenceLimit) {
    u8 *nextTilePairsOut;
    s32 offsetX, offsetY;
    s8 directionTileX, directionTileY;
    u32 i;
    s32 tileCount;
    s32 heightLimit;
    i = tileCount = 0;
    heightLimit = heightDifferenceLimit;
    goto cond;
body:
    nextTilePairsOut = tilePairsOut == 0 ? 0 : tilePairsOut + tileCount * 2;
    offsetX = gBattleDirectionalSweepFirstXOffset[i * 2];
    directionTileX = originTileX + offsetX;
    offsetY = gBattleDirectionalSweepOffsetTail[i * 2];
    directionTileY = originTileY + offsetY;
    tileCount += Battle_CollectDirectionalOffsetTiles(nextTilePairsOut, unit, originTileX, originTileY, directionTileX, directionTileY, heightLimit);
    i++;
cond:
    if (i < 4) goto body;
    return tileCount;
}
#pragma pop

#pragma push
#pragma opt_common_subs off
#pragma opt_lifetimes off
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Map_GetTileInfo(void *buf, u8 x, u8 y);
extern s32 abs(s32 x);
extern s32 Map_GetTileHeightForMovementProfile(s32 movementProfile, void *buf);
extern s32 Battle_CollectRayTilesWithinHeightDifference(u8 *out, s32 unit, s32 x, s32 y, s32 tileStepX, s32 tileStepY, s32 range, s32 thr, s32 ang, u8 footprintOriginTileX, u8 footprintOriginTileY);
s32 Battle_CollectThreeParallelRayTiles(u8 *tilePairsOut, s32 unit, s32 x, s32 y, s8 directionTileX, s8 directionTileY, s32 maximumRayStep, s32 maximumHeightDifference, s32 mapWidthTiles, s32 mapHeightTiles) {
    s32 stepX;
    s32 stepY;
    s32 b;
    s32 t;
    s32 yy;
    s32 n;
    u32 tileInfo[3];
    s32 movementProfile;
    u8 uy;
    u8 ux;
    s64 q;
    q = (s32)tilePairsOut;
    b = (s32)q;
    q = y;
    yy = (s32)q;
    n = 0;
    movementProfile = Unit_GetBattleSlotProperty(unit, 0x45);
    uy = (u8)yy;
    ux = (u8)x;
    if (Map_GetTileInfo(tileInfo, ux, uy) == 0) return n;
    stepX = (s8)((u32)directionTileX - (u32)x);
    stepY = (s8)((u32)directionTileY - (u32)yy);
    t = abs(stepX);
    if (t < abs(stepY)) stepX = 0;
    else stepY = 0;
    if (stepX != 0) stepX = (s8)(stepX / abs(stepX));
    if (stepY != 0) stepY = (s8)(stepY / abs(stepY));
    t = (s32)((u32)x + (u32)stepX);
    yy = (s32)((u32)yy + (u32)stepY);
    x = Map_GetTileHeightForMovementProfile(movementProfile, tileInfo);
    n += (u32)Battle_CollectRayTilesWithinHeightDifference(b == 0 ? 0 : (u8 *)b, unit, (s8)t, (s8)yy, stepX, stepY, maximumRayStep, maximumHeightDifference, x, ux, uy);
    n += (u32)Battle_CollectRayTilesWithinHeightDifference(b == 0 ? 0 : (u8 *)((u32)b + (u32)n * 2u), unit, (s8)((u32)t + (u32)stepY), (s8)((u32)yy + (u32)stepX), stepX, stepY, maximumRayStep, maximumHeightDifference, x, ux, uy);
    return n + (u32)Battle_CollectRayTilesWithinHeightDifference(b == 0 ? 0 : (u8 *)((u32)b + (u32)n * 2u), unit, (s8)((u32)t - (u32)stepY), (s8)((u32)yy - (u32)stepX), stepX, stepY, maximumRayStep, maximumHeightDifference, x, ux, uy);
}
#pragma pop

#pragma push
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
#pragma opt_strength_reduction off
s32 Battle_CollectFourDirectionalWideRayTiles(u8 *tilePairsOut, s32 unit, s32 originTileX, s32 originTileY, s32 maximumRayStep, s32 maximumHeightDifference) {
    u8 mapSizeTiles[2];
    s32 n;
    u32 i;
    s32 sy;
    s32 sx;
    s32 offsetX;
    s32 offsetY;
    s32 directionTileX;
    s32 directionTileY;
    Map_GetTileDimensions(&mapSizeTiles[1], &mapSizeTiles[0]);
    sx = (s8)originTileX;
    n = 0;
    sy = (s8)originTileY;
    i = 0;
    goto cond;
body:
    offsetX = gBattleDirectionalSweepFirstXOffset[i * 2];
    offsetY = gBattleDirectionalSweepOffsetTail[i * 2];
    directionTileX = originTileX + offsetX;
    directionTileY = originTileY + offsetY;
    n += Battle_CollectThreeParallelRayTiles(tilePairsOut == 0 ? 0 : tilePairsOut + n * 2, unit, sx, sy, directionTileX, directionTileY, maximumRayStep, maximumHeightDifference, mapSizeTiles[1], mapSizeTiles[0]);
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
#pragma pop
