#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
extern u8 *AbilityData_GetRecord(s32 abilityId);
extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
extern s32 Unit_GetNthWeapon(s32 unit, s32 weaponIndex);
extern s32 Battle_CollectUnitFootprintTargetTiles(void *tilePairsOut, s32 sourceUnit, s32 sourceTileX, s32 sourceTileY, s32 footprintTargetMode);
extern s32 Battle_BuildAbilityTileList(void *tilePairsOut, s32 actingUnit, s32 weaponId, s32 abilityId, s32 tileListFlags, u8 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY);
extern void *Mem_AllocHeap5(s32 n);
extern void *UnitActorManager_FindActorCoveringTile(void *actorManager, u32 tileX, u32 tileY);
extern s32 UnitActor_GetUnit(void *actor);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32 actingUnit, u32 abilityId, s32 weaponId);
extern s32 Array_ContainsS32(s32 *values, s32 valueCount, s32 value);
extern s32 Battle_GetAbilityTargetResultClass(void *battleContext, u32 abilityId, s32 sourceUnit, s32 targetUnit);
extern void Mem_Free(void *p);
typedef struct { u32 pad : 1; u32 b1 : 1; } Fl;
typedef struct { u8 pad[0x20]; Fl f20; } Inf;
static inline s32 chk(s32 unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}
s32 Battle_CollectAbilityTargetUnits(s32 *targetUnitsOut, u8 *battleContext, s32 actingUnit, void *actingActor, u32 *abilitySelection, s8 targetTileX, s8 targetTileY, s32 footprintTargetMode)
{
    s32 tileIndex;
    s32 tileCount;
    s32 weaponId;
    u8 sourceTileX, sourceTileY;
    s32 *targetTilePairs;
    void *targetActor;
    s32 targetUnitCount;
    s32 targetUnit;
    Inf *abilityRecord;
    abilityRecord = (Inf *)AbilityData_GetRecord(*abilitySelection);
    Unit_GetTilePosition(actingUnit, &sourceTileX, &sourceTileY);
    weaponId = Unit_GetNthWeapon(actingUnit, 0);
    if (footprintTargetMode != 0) {
        tileCount = Battle_CollectUnitFootprintTargetTiles(0, actingUnit, sourceTileX, sourceTileY, footprintTargetMode);
    } else {
        tileCount = Battle_BuildAbilityTileList(0, actingUnit, weaponId, (u16)*abilitySelection, 1, sourceTileX, sourceTileY, targetTileX, targetTileY);
    }
    if (tileCount == 0) return 0;
    targetTilePairs = Mem_AllocHeap5(tileCount * 2);
    if (footprintTargetMode != 0) {
        Battle_CollectUnitFootprintTargetTiles(targetTilePairs, actingUnit, sourceTileX, sourceTileY, footprintTargetMode);
    } else {
        Battle_BuildAbilityTileList(targetTilePairs, actingUnit, weaponId, (u16)*abilitySelection, 1, sourceTileX, sourceTileY, targetTileX, targetTileY);
    }
    targetUnitCount = 0;
    tileIndex = 0;
    goto cond;
body:
    targetActor = UnitActorManager_FindActorCoveringTile(battleContext + 0x1b8 + 0x9c00, ((u8 *)targetTilePairs)[tileIndex * 2], ((u8 *)targetTilePairs)[tileIndex * 2 + 1]);
    if (targetActor == 0) goto next;
    if (chk(UnitActor_GetUnit(targetActor))) goto next;
    if (targetActor == actingActor) {
        if (Battle_HasWeaponAttackAreaExpansion(actingUnit, (u16)*abilitySelection, weaponId) == 0 && abilityRecord->f20.b1 == 0) goto next;
    }
    targetUnit = UnitActor_GetUnit(targetActor);
    if (Array_ContainsS32(targetUnitsOut, targetUnitCount, targetUnit) != 0) goto next;
    if (Battle_GetAbilityTargetResultClass(battleContext, (u16)*abilitySelection, actingUnit, targetUnit) == 0) goto next;
    targetUnitsOut[targetUnitCount] = UnitActor_GetUnit(targetActor);
    targetUnitCount++;
next:
    tileIndex++;
cond:
    if (tileIndex < tileCount) goto body;
    Mem_Free(targetTilePairs);
    return targetUnitCount;
}
