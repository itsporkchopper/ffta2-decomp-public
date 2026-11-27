#include "types.h"
typedef struct { u8 p0[0xb]; u8 areaKind; } S;
extern void *__alloca(u32 n);
extern S *AbilityData_GetRecord(s32 abilityId);
extern void UnitActor_GetRenderPositionByUnit(s32 unit, s16 *renderPositionOut);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 unit, s32 b);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 abilityId);
extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, s32 actingUnit, s32 weaponId, s32 abilityId, s32 tileListFlags, s32 sourceTileX, s32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern void Map_GetTileSurfaceWorldPosition(s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut, s32 tileX, s32 tileY);
extern void Map_ProjectWorldPosition(s16 *screenXOut, s16 *screenYOut, s16 *depthOut, s32 worldX, s32 worldHeight, s32 worldZ);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Battle_CalculateAbilityTargetCameraPosition(s16 *cameraPositionOut, s32 actingUnit, u8 weaponId, s32 abilityId, u16 footprintTargetMode, s8 targetTileX, s8 targetTileY)
{
    u8 *buf;
    s16 v[3];
    u8 sourceTileX, sourceTileY;
    s32 tileCount, tileIndex, worldXSum, worldHeightSum, worldZSum;
    s32 tileListWeaponId = weaponId;
    buf = (u8 *)AbilityData_GetRecord(abilityId);
    UnitActor_GetRenderPositionByUnit(actingUnit, v);
    cameraPositionOut[0] = v[0] - 0x80;
    cameraPositionOut[1] = v[1] - 0x60;
    cameraPositionOut[2] = 0;
    if (Battle_UsesAutomaticUnitCommandInput(actingUnit, 0) != 0) {
        if (Ability_UsesMapObjectPlacementTargeting(abilityId) != 0) return;
    }
    if (footprintTargetMode != 0) return;
    {
        u32 areaKind = ((S *)buf)->areaKind;
        if (areaKind != 1 && areaKind != 4 && areaKind != 5 && areaKind != 8 && areaKind != 0xb && areaKind != 0xd && areaKind != 0xe && areaKind != 0x12 && areaKind != 0x13) goto go;
        return;
    go:;
    }
    Unit_GetTilePosition(actingUnit, &sourceTileX, &sourceTileY);
    tileCount = Battle_BuildAbilityTileList(0, actingUnit, tileListWeaponId, abilityId, 1, sourceTileX, sourceTileY, targetTileX, targetTileY);
    if (tileCount == 0) return;
    {
        buf = (u8 *)__alloca(tileCount * 2);
        Battle_BuildAbilityTileList(buf, actingUnit, tileListWeaponId, abilityId, 1, sourceTileX, sourceTileY, targetTileX, targetTileY);
        tileIndex = worldXSum = worldHeightSum = worldZSum = 0;
        goto cond;
    body:
        Map_GetTileSurfaceWorldPosition(&v[0], &v[1], &v[2], buf[tileIndex * 2], buf[tileIndex * 2 + 1]);
        worldXSum += v[0];
        worldHeightSum += v[1];
        worldZSum += v[2];
        tileIndex++;
    cond:
        if (tileIndex < tileCount) goto body;
        {
            s32 averageWorldX = worldXSum / tileCount;
            s32 averageWorldHeight = worldHeightSum / tileCount;
            s32 averageWorldZ = worldZSum / tileCount;
            Map_ProjectWorldPosition(&v[0], &v[1], &v[2], (s16)averageWorldX, (s16)averageWorldHeight, (s16)averageWorldZ);
        }
    }
    cameraPositionOut[0] = v[0] - 0x80;
    cameraPositionOut[1] = v[1] - 0x60;
    cameraPositionOut[2] = 0;
}
