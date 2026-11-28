#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
typedef struct { u8 b0; u8 b1; u8 targetTileScore; u8 b3; } ScoredAiTargetGridCellView;
typedef struct { u8 p[0xb]; u8 areaKind; u8 p2[0x14]; u32 pad0 : 1; u32 allowsSelfTarget : 1; u32 pad2 : 17; u32 f19 : 1; } ScoredAiTargetAbilityPrefixView;
typedef struct { u32 actingUnit; u8 sourceTileX; u8 sourceTileY; u8 p6[2]; u8 gridWidthTiles; u8 gridHeightTiles; } ScoredAiTargetContextPrefixView;
extern u16 *Battle_GetAiTargetTileIndexList(ScoredAiTargetContextPrefixView *aiContext);
extern u8 *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern s32 Battle_ClassifyAiAbilityTargetEligibility(ScoredAiTargetContextPrefixView *aiContext, u32 targetUnit, u32 abilityId);
extern s32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 Unit_GetFootprintTiles(u8 *tilePairsOut, u32 unit, u32 originTileX, u32 originTileY);
extern u16 Unit_GetNthWeapon(u32 unit, s32 weaponIndex);
extern ScoredAiTargetAbilityPrefixView *AbilityData_GetRecord(u32 abilityId);
extern s32 Battle_CheckAbilityPlacementTile(u32 unit, u32 abilityId, u32 tileX, u32 tileY);
extern ScoredAiTargetGridCellView *Battle_GetAiGridCellRecord(ScoredAiTargetContextPrefixView *aiContext, u32 tileX, u32 tileY);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 unit, u16 weaponId, u32 abilityId, s32 flags, s32 sourceTileX, s32 sourceTileY, s8 targetTileX, s32 targetTileY);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u32 actorAddress, u32 tileX, u32 tileY, s32 z);
extern s32 Ability_UsesDiamondTargetingExceptAdjacentCase(u32 abilityId);
extern u32 Battle_FindFilteredUnitAtFootprintTile(u32 footprintReferenceUnit, u32 tileX, u32 tileY, u32 referenceTileX, u32 referenceTileY);
extern s32 Unit_FootprintIntersectsTileList(u8 *tilePairs, s32 tileCount, u32 unit);
extern s32 Battle_ScoreAiAbilityFootprint(ScoredAiTargetContextPrefixView *aiContext, u8 *affectedTilePairs, s32 affectedTileCount, u32 abilityId, u32 candidateTileX, u32 candidateTileY, s32 footprintReferenceUnit);
extern s32 Battle_HasAiTargetTileIndex(ScoredAiTargetContextPrefixView *aiContext, u32 tileIndex);
s32 Battle_BuildScoredAiTargetTileList(ScoredAiTargetContextPrefixView *aiContext, u32 evaluatedUnit, u32 abilityId)
{
    s32 footprintTileIndex;
    s32 footprintTileCount;
    s32 evaluatedAnchorTileY;
    s32 gridCellIndex;
    u16 weaponId;
    u8 actingAnchorTileX;
    u8 actingAnchorTileY;
    u32 actingUnitActor;
    ScoredAiTargetAbilityPrefixView *abilityRecord;
    u16 *targetTileIndexList;
    u8 evaluatedUnitFootprintTiles[0x14];
    s32 gridCellCount;
    s32 dummy_;
    s32 originTileIndex;
    s32 originTileCount;
    s32 abilityTileCount;
    s32 evaluatedFootprintTileY;
    s32 evaluatedUnitTileX;
    targetTileIndexList = Battle_GetAiTargetTileIndexList(aiContext);
    actingUnitActor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, aiContext->actingUnit);
    if (Battle_ClassifyAiAbilityTargetEligibility(aiContext, evaluatedUnit, abilityId) <= 0) return 0;
    actingAnchorTileX = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2e) & 0xff;
    actingAnchorTileY = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2f) & 0xff;
    evaluatedUnitTileX = Unit_GetBattleSlotProperty(evaluatedUnit, 0x2e) & 0xff;
    evaluatedAnchorTileY = Unit_GetBattleSlotProperty(evaluatedUnit, 0x2f) & 0xff;
    footprintTileCount = Unit_GetFootprintTiles(evaluatedUnitFootprintTiles, evaluatedUnit, evaluatedUnitTileX, evaluatedAnchorTileY);
    weaponId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
    gridCellCount = (s16)aiContext->gridWidthTiles * (s16)aiContext->gridHeightTiles;
    gridCellIndex = 0;
    goto ci;
bi:
    ((u8 *)aiContext + gridCellIndex * 4 + 0x11000)[0xe] = 0;
    gridCellIndex++;
ci:
    if (gridCellIndex < gridCellCount) goto bi;
    targetTileIndexList[0x400] = 0;
    abilityRecord = AbilityData_GetRecord(abilityId);
    if (evaluatedUnit == aiContext->actingUnit) goto end;
    if (abilityRecord->areaKind == 5) {
        u32 yy;
        s32 placementTileX;
        s32 placementTileY;
        u16 *cp;
        placementTileY = 0;
        goto cy;
    by:
        placementTileX = 0;
        goto cx;
    bx:
        if (Battle_CheckAbilityPlacementTile(aiContext->actingUnit, abilityId, placementTileX & 0xff, placementTileY & 0xff) != 0) {
            ScoredAiTargetGridCellView *gridCell = Battle_GetAiGridCellRecord(aiContext, placementTileX & 0xff, placementTileY & 0xff);
            gridCell->targetTileScore = 0xff - gridCell->b0;
            targetTileIndexList[targetTileIndexList[0x400]] = aiContext->gridWidthTiles * (placementTileY & 0xff) + (placementTileX & 0xff);
            targetTileIndexList[0x400]++;
        }
        placementTileX++;
    cx:
        if (placementTileX < aiContext->gridWidthTiles) goto bx;
        placementTileY++;
    cy:
        if (placementTileY < aiContext->gridHeightTiles) goto by;
        goto end;
    } else {
        u8 *tileWorkspaceBase;
        u16 *targetTileCountPointer;
        u8 *originTilePairs;
        u8 *abilityTilePairs;
        tileWorkspaceBase = (u8 *)aiContext + 8;
        originTilePairs = tileWorkspaceBase + 0x10000;
        abilityTilePairs = tileWorkspaceBase + 0x10800;
        footprintTileIndex = 0;
        goto cii;
    bii:
        evaluatedUnitTileX = evaluatedUnitFootprintTiles[footprintTileIndex * 2];
        evaluatedFootprintTileY = (evaluatedUnitFootprintTiles + footprintTileIndex * 2)[1];
        originTileCount = Battle_BuildAbilityTileList(originTilePairs, aiContext->actingUnit, weaponId, abilityId, 0x10, evaluatedUnitTileX, evaluatedFootprintTileY, (s8)actingAnchorTileX, (s8)actingAnchorTileY);
        originTileIndex = 0;
        targetTileCountPointer = &targetTileIndexList[0x400];
        goto cj;
    bj:
        if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, originTilePairs[originTileIndex * 2], (originTilePairs + originTileIndex * 2)[1], 0xff) == 0) goto nj;
        abilityTileCount = Battle_BuildAbilityTileList(abilityTilePairs, aiContext->actingUnit, weaponId, abilityId, 1, originTilePairs[originTileIndex * 2], (originTilePairs + originTileIndex * 2)[1], (s8)evaluatedUnitTileX, (s8)evaluatedFootprintTileY);
        if (Ability_UsesDiamondTargetingExceptAdjacentCase(abilityId) == 0 || abilityRecord->f19 == 0) {
            u32 footprintTileUnit;
            s32 footprintScore;
            u32 targetTileIndex;
            footprintTileUnit = Battle_FindFilteredUnitAtFootprintTile(aiContext->actingUnit, evaluatedUnitTileX, evaluatedFootprintTileY, aiContext->sourceTileX, aiContext->sourceTileY);
            if (footprintTileUnit == 0) goto nj;
            if (abilityRecord->allowsSelfTarget == 0 && footprintTileUnit == aiContext->actingUnit) goto nj;
            if (Unit_FootprintIntersectsTileList(abilityTilePairs, abilityTileCount, evaluatedUnit) == 0) goto nj;
            footprintScore = Battle_ScoreAiAbilityFootprint(aiContext, abilityTilePairs, abilityTileCount, abilityId, originTilePairs[originTileIndex * 2], (originTilePairs + originTileIndex * 2)[1], 0);
            if (footprintScore == 0) goto nj;
            Battle_GetAiGridCellRecord(aiContext, evaluatedUnitTileX, evaluatedFootprintTileY)->targetTileScore = footprintScore;
            targetTileIndex = (u16)(aiContext->gridWidthTiles * evaluatedFootprintTileY + evaluatedUnitTileX);
            if (Battle_HasAiTargetTileIndex(aiContext, targetTileIndex) != 0) goto nj;
            targetTileIndexList[targetTileIndexList[0x400]] = targetTileIndex;
            targetTileIndexList[0x400]++;
            goto nii;
        } else {
            s32 abilityTileIndex;
            abilityTileIndex = 0;
            goto cm;
        bm:
            {
                s32 secondaryAbilityTileCount;
                s32 footprintScore;
                u32 targetTileIndex;
                secondaryAbilityTileCount = Battle_BuildAbilityTileList(tileWorkspaceBase + 0x10c00, aiContext->actingUnit, weaponId, abilityId, 1, originTilePairs[originTileIndex * 2], (originTilePairs + originTileIndex * 2)[1], (s8)abilityTilePairs[abilityTileIndex * 2], (s8)(abilityTilePairs + abilityTileIndex * 2)[1]);
                if (secondaryAbilityTileCount == 0) goto nm;
                if (Unit_FootprintIntersectsTileList(tileWorkspaceBase + 0x10c00, secondaryAbilityTileCount, evaluatedUnit) == 0) goto nm;
                footprintScore = Battle_ScoreAiAbilityFootprint(aiContext, tileWorkspaceBase + 0x10c00, secondaryAbilityTileCount, abilityId, originTilePairs[originTileIndex * 2], (originTilePairs + originTileIndex * 2)[1], 0);
                if (footprintScore == 0) goto nm;
                Battle_GetAiGridCellRecord(aiContext, abilityTilePairs[abilityTileIndex * 2], (abilityTilePairs + abilityTileIndex * 2)[1])->targetTileScore = footprintScore;
                targetTileIndex = (u16)(aiContext->gridWidthTiles * (abilityTilePairs + abilityTileIndex * 2)[1] + abilityTilePairs[abilityTileIndex * 2]);
                if (Battle_HasAiTargetTileIndex(aiContext, targetTileIndex) != 0) goto nm;
                targetTileIndexList[*targetTileCountPointer] = targetTileIndex;
                (*targetTileCountPointer)++;
            }
        nm:
            abilityTileIndex++;
        cm:
            if (abilityTileIndex < abilityTileCount) goto bm;
        }
    nj:
        originTileIndex++;
    cj:
        if (originTileIndex < originTileCount) goto bj;
    nii:
        footprintTileIndex++;
    cii:
        if (footprintTileIndex < footprintTileCount) goto bii;
    }
end:
    return targetTileIndexList[0x400] != 0;
}
