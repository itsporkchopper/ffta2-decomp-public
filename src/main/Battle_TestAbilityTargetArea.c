#include "ability_data.h"
#include "unit.h"
#include "battle_context.h"
typedef struct { u8 tileX, tileY; } AbilityTargetTilePair;
#include "save_data.h"
#include "script_vm.h"
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32);
extern s32 Ability_UsesContiguousTargetDisplacement(s32);
extern s32 Battle_BuildAbilityTileList(AbilityTargetTilePair *, s32, u16, u16, s32, u8, u8, s8, s8);
extern s32 Ability_UsesTargetModeEighteen(s32);
extern AbilityTargetTilePair *Mem_AllocHeap5(s32);
extern s32 UnitActorManager_FindActorCoveringTile(s32, s32, s32);
extern void *BattleMapObject_FindFirstEntryAtTile(s32, s32, s32);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *);
extern s32 Unit_GetProperty(s32, s32);
extern u32 BattleMapObject_IsTileAuxPlaybackAllowed(SaveMapObjectTileData *);
extern s32 Dir_FromDelta(s32, s32);
extern s32 Unit_IsAdjacentChocoboTargetAllowed(s32, s32);
extern s32 UnitActor_GetUnit(s32);
extern s32 Battle_GetAbilityTargetResultClass(s32, s32, s32, s32);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32, s32, s32);
extern s32 Ability_PrefersDirectionTargetSelection(s32);
extern s32 Ability_SkipsTargetTileOccupantRequirement(s32);
extern s32 UnitList_CollectUnitsWithUnsetTilePosition(u32 *, s32);
extern s32 Ability_HasEffectType2A(s32);
extern s32 Battle_SelectUnitsForFreeTiles(u32 *, s32, AbilityTargetTilePair *, s32);
extern void Mem_Free(void *);
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_TestAbilityTargetArea(BattleContext *battleContext, s32 actingUnit, u16 weaponId, u16 abilityId, u8 sourceTileX, u8 sourceTileY, u8 targetTileX, u8 targetTileY, s32 tileListFlags, s32 confirmationCheck, s32 useAdjacentTargetCheck, u32 *targetTileHasNoActorOut)
{
    u32 unsetPositionUnitsForEmptyTarget[12];
    u32 unsetPositionUnitCandidates[12];
    s32 targetTileCount;
    s32 anyTargetAllowed;
    s32 selectedTargetActorAllowed;
    s32 selectedTileInArea;
    s32 sourceTileActorAllowed;
    s32 savedCursorMode;
    u32 checksSinceYield;
    AbilityDataRecord *abilityRecord;
    AbilityTargetTilePair *targetTiles;
    s32 targetActor;
    s32 idx;
    s32 targetCheckResult;
    s32 anyTileAuxPlaybackAllowed;
    s32 unitCandidateCount;
    s8 signedTargetTileY;
    s8 signedTargetTileX;
    savedCursorMode = MapCursor_GetMode();
    if (Ability_UsesContiguousTargetDisplacement(abilityId) != 0) return 1;
    *(volatile u32 *)targetTileHasNoActorOut = 0;
    ScriptVm_ClearGlobals(battleContext->calcRuntime.vm, 0x10);
    abilityRecord = AbilityData_GetRecord(abilityId);
    signedTargetTileY = (s8)targetTileY;
    signedTargetTileX = (s8)targetTileX;
    idx = tileListFlags;
    targetTileCount = Battle_BuildAbilityTileList(0, actingUnit, weaponId, abilityId, idx, sourceTileX, sourceTileY, signedTargetTileX, signedTargetTileY);
    if (targetTileCount == 0) return 0;
    if (Ability_UsesTargetModeEighteen(abilityId) != 0) return 1;
    targetTiles = Mem_AllocHeap5(targetTileCount * 2u);
    Battle_BuildAbilityTileList(targetTiles, actingUnit, weaponId, abilityId, idx, sourceTileX, sourceTileY, signedTargetTileX, signedTargetTileY);
    selectedTargetActorAllowed = 0;
    anyTargetAllowed = 0;
    selectedTileInArea = 0;
    sourceTileActorAllowed = 0;
    anyTileAuxPlaybackAllowed = 0;
    if (savedCursorMode == 1 || savedCursorMode == 4) MapCursor_SetMode(4);
    else MapCursor_SetMode(selectedTargetActorAllowed);
    idx = 0;
    checksSinceYield = idx;
    goto lc;
lb:
    {
        targetActor = UnitActorManager_FindActorCoveringTile((s32)&battleContext->actorManager, targetTiles[idx].tileX, targetTiles[idx].tileY);
        {
            void *tileObjectEntry = BattleMapObject_FindFirstEntryAtTile((s32)battleContext->mapObjectManager, targetTiles[idx].tileX, targetTiles[idx].tileY);
            if (tileObjectEntry != 0) {
                SaveMapObjectTileData *tileObjectData = BattleMapObject_GetTileData(tileObjectEntry);
                BOOL actingUnitFlagsBit0Set = (Unit_GetProperty(actingUnit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
                if (!actingUnitFlagsBit0Set) anyTileAuxPlaybackAllowed |= BattleMapObject_IsTileAuxPlaybackAllowed(tileObjectData);
                else anyTileAuxPlaybackAllowed |= tileObjectData->auxPlaybackOverride;
            }
        }
        if (targetTileX == targetTiles[idx].tileX && targetTileY == targetTiles[idx].tileY) {
            selectedTileInArea = 1;
            if (targetActor == 0) *targetTileHasNoActorOut = 1;
        }
        targetCheckResult = 0;
        if (useAdjacentTargetCheck != 0) {
            if (Unit_IsAdjacentChocoboTargetAllowed(actingUnit, Dir_FromDelta((s8)(targetTiles[idx].tileX - (u32)sourceTileX), (s8)(targetTiles[idx].tileY - (u32)sourceTileY))) != 0) targetCheckResult = 1;
        } else if (tileListFlags == 1 || (targetTileX == targetTiles[idx].tileX && targetTileY == targetTiles[idx].tileY)) {
            s32 targetUnit;
            if (targetActor == 0) targetUnit = 0;
            else targetUnit = UnitActor_GetUnit(targetActor);
            targetCheckResult = Battle_GetAbilityTargetResultClass((s32)battleContext, abilityId, actingUnit, targetUnit);
            checksSinceYield = (u8)(checksSinceYield + 1);
            if (checksSinceYield >= 8) {
                battleContext->task->yield(1);
                checksSinceYield = 0;
            }
        }
        if (targetCheckResult != 0) {
            anyTargetAllowed = 1;
            if (targetTileX == targetTiles[idx].tileX && targetTileY == targetTiles[idx].tileY) {
                if (targetActor != 0) selectedTargetActorAllowed = 1;
            }
            if (sourceTileX == targetTiles[idx].tileX && sourceTileY == targetTiles[idx].tileY) {
                if (targetActor != 0) sourceTileActorAllowed = 1;
            }
        }
    }
    idx++;
lc:
    if (idx < targetTileCount) goto lb;
    if (sourceTileActorAllowed != 0 && abilityRecord->flags.bits.flag01 == 0) {
        if (abilityId != 0x31f) { targetCheckResult = 0; goto end; }
        if (Battle_HasWeaponAttackAreaExpansion(actingUnit, abilityId, weaponId) == 0) { targetCheckResult = 0; goto end; }
    }
    if (confirmationCheck == 0) {
        if (selectedTileInArea == 0) {
            if (Ability_PrefersDirectionTargetSelection(abilityId) == 0) targetCheckResult = 0;
            else targetCheckResult = anyTargetAllowed;
            goto end;
        }
        if (abilityRecord->effects[0].eligibility == 2) { targetCheckResult = 1; goto end; }
        if (Ability_SkipsTargetTileOccupantRequirement(abilityId) != 0 || Battle_HasWeaponAttackAreaExpansion(actingUnit, abilityId, weaponId) != 0) {
            if (abilityRecord->effects[0].eligibility != 8) { targetCheckResult = 1; goto end; }
        }
        targetCheckResult = (selectedTargetActorAllowed != 0);
        if (abilityRecord->effects[0].eligibility == 8 && targetCheckResult == 0) {
            if (abilityRecord->unk_0f == 1) {
                if (UnitList_CollectUnitsWithUnsetTilePosition(unsetPositionUnitsForEmptyTarget, 0xc) == 0) goto end;
                targetCheckResult = (*targetTileHasNoActorOut != 0);
            } else {
                targetCheckResult = (*targetTileHasNoActorOut != 0);
            }
        }
        goto end;
    }
    if (Ability_HasEffectType2A(abilityId) != 0 && anyTargetAllowed == 0) {
        unitCandidateCount = UnitList_CollectUnitsWithUnsetTilePosition(unsetPositionUnitCandidates, 0xc);
        if (abilityRecord->areaKind != 5) unitCandidateCount = Battle_SelectUnitsForFreeTiles(unsetPositionUnitCandidates, unitCandidateCount, targetTiles, targetTileCount);
        if (unitCandidateCount != 0) {
            targetCheckResult = 0;
            idx = targetCheckResult;
            goto c2;
        b2:
            targetCheckResult = Battle_GetAbilityTargetResultClass((s32)battleContext, abilityId, actingUnit, unsetPositionUnitCandidates[idx]);
            if (targetCheckResult != 0) goto end;
            idx++;
        c2:
            if (idx < unitCandidateCount) goto b2;
            idx = 0;
            goto end;
        }
    }
    if (abilityRecord->effects[0].eligibility == 2) {
        targetCheckResult = (anyTileAuxPlaybackAllowed != 0);
    } else if (abilityRecord->effects[0].eligibility == 8) {
        targetCheckResult = (anyTargetAllowed != 0);
    } else if (Ability_SkipsTargetTileOccupantRequirement(abilityId) != 0 || Battle_HasWeaponAttackAreaExpansion(actingUnit, abilityId, weaponId) != 0) {
        targetCheckResult = (anyTargetAllowed != 0);
    } else {
        targetCheckResult = (selectedTargetActorAllowed != 0);
    }
end:
    MapCursor_SetMode(savedCursorMode);
    Mem_Free(targetTiles);
    return targetCheckResult != 0;
}
