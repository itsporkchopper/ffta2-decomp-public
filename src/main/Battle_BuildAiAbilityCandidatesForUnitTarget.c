#include "types.h"

typedef struct { u8 x, y; } Pr;
typedef struct { u32 actingUnit; u8 pad4[4]; u8 mapWidthTiles; u8 mapHeightTiles; u8 pad[0x1084 - 0xa]; s32 positionCandidateCount; } AiUnitTargetCandidatePrefixView;
typedef struct { u8 pad[5]; u8 attackRangeTiles; } AiUnitTargetWeaponRangePrefixView;
typedef struct { u8 pad[0x38]; u32 resolvedUnit; u8 pad2[8]; } AiUnitTargetArcResultView;

extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern s32 Unit_GetFootprintTiles(u8 *tilePairsOut, u32 unit, u32 anchorTileX, u32 anchorTileY);
extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, u32 weaponItemId, u32 abilityId, u32 d, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern s32 Battle_CheckAbilityPlacementTile(u32 unit, u32 abilityId, u32 tileX, u32 tileY);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *unitActor, u32 tileX, u32 tileY, u32 searchCostLimit);
extern s32 Unit_FootprintIntersectsTileList(u8 *tilePairs, s32 tileCount, u32 unit);
extern s32 Battle_UsesItemArcTargetResolution(u32 weaponItemId, u32 abilityId);
extern AiUnitTargetWeaponRangePrefixView *ItemData_GetRecord(u32 itemId);
extern s32 BattleVisual_BuildTileToTileArc(u32 sourceUnit, u32 targetUnit, u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY, u32 rangeTiles, AiUnitTargetArcResultView *arcResultOut, u32 z);
extern s32 Battle_ScoreAiAbilityFootprint(void *aiContext, u8 *affectedTilePairs, s32 affectedTileCount, u32 abilityId, u32 candidateTileX, u32 candidateTileY, u32 z);
extern u8 *Battle_GetAiGridCellRecord(AiUnitTargetCandidatePrefixView *aiContext, u32 tileX, u32 tileY);
extern u8 *Battle_AllocateAiPositionCandidate(AiUnitTargetCandidatePrefixView *aiContext);
extern u32 Rand_NextU32(u32 a);

#pragma opt_strength_reduction off
s32 Battle_BuildAiAbilityCandidatesForUnitTarget(AiUnitTargetCandidatePrefixView *aiContext, u32 abilityId, u32 targetUnit, s32 searchCostLimitOverride)
{
    s32 candidateTileIndex;
    s32 affectedTileCount;
    s32 targetFootprintTileCount;
    Pr targetFootprintTiles[10];
    u8 *gridCellRecord;
    u32 searchCostLimit;
    u8 *candidateRecord;
    AiUnitTargetArcResultView arcResult;
    s32 targetAnchorTileX;
    s32 candidateScore;
    s32 targetFootprintTileIndex;
    Pr *candidateActorTile;
    u32 weaponItemId;
    u8 *actingUnitActor;
    Pr *targetFootprintTile;
    s32 candidateTileCount;
    u8 *candidateActorTiles;
    u8 *affectedTiles;
    s32 targetAnchorTileY;

    if (searchCostLimitOverride >= 0) {
        searchCostLimit = searchCostLimitOverride & 0xff;
    } else {
        searchCostLimit = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x34) & 0xff;
    }
    aiContext->positionCandidateCount = 0;
    actingUnitActor = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, aiContext->actingUnit);
    targetAnchorTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    targetAnchorTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    targetFootprintTileCount = Unit_GetFootprintTiles((u8 *)targetFootprintTiles, targetUnit, targetAnchorTileX & 0xff, targetAnchorTileY & 0xff);
    weaponItemId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
    affectedTiles = (u8 *)aiContext + 0x10808;
    candidateActorTiles = (u8 *)aiContext + 0x10008;
    targetFootprintTileIndex = 0;
    goto kc;
kb:
    targetFootprintTile = &targetFootprintTiles[targetFootprintTileIndex];
    candidateTileCount = Battle_BuildAbilityTileList(candidateActorTiles, aiContext->actingUnit, weaponItemId, abilityId, 0x10, targetFootprintTile->x, targetFootprintTile->y, (s8)targetFootprintTile->x, (s8)targetFootprintTile->y);
    candidateTileIndex = 0;
    goto jc;
jb:
    candidateActorTile = &((Pr *)candidateActorTiles)[candidateTileIndex];
    if (Battle_CheckAbilityPlacementTile(aiContext->actingUnit, abilityId, ((Pr *)candidateActorTiles)[candidateTileIndex].x, candidateActorTile->y) == 0) goto next;
    if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, candidateActorTile->x, candidateActorTile->y, searchCostLimit) == 0) goto next;
    affectedTileCount = Battle_BuildAbilityTileList(affectedTiles, aiContext->actingUnit, weaponItemId, abilityId, 1, candidateActorTile->x, candidateActorTile->y, (s8)targetFootprintTile->x, (s8)targetFootprintTile->y);
    if (Unit_FootprintIntersectsTileList(affectedTiles, affectedTileCount, targetUnit) == 0) goto next;
    if (Battle_UsesItemArcTargetResolution(weaponItemId, abilityId) != 0) {
        AiUnitTargetWeaponRangePrefixView *weaponRecord = ItemData_GetRecord(weaponItemId);
        if (BattleVisual_BuildTileToTileArc(aiContext->actingUnit, targetUnit, candidateActorTile->x, candidateActorTile->y, targetFootprintTile->x, targetFootprintTile->y, weaponRecord->attackRangeTiles, &arcResult, 0) == 0) goto next;
        if (arcResult.resolvedUnit != targetUnit) goto next;
    }
    candidateScore = Battle_ScoreAiAbilityFootprint(aiContext, affectedTiles, affectedTileCount, abilityId, candidateActorTile->x, candidateActorTile->y, aiContext->actingUnit);
    if (candidateScore == 0) goto next;
    if (candidateScore > 0xff) candidateScore = 0xff;
    if (candidateScore < 0) candidateScore = 0;
    gridCellRecord = Battle_GetAiGridCellRecord(aiContext, candidateActorTile->x, candidateActorTile->y);
    candidateRecord = Battle_AllocateAiPositionCandidate(aiContext);
    if (candidateRecord == 0) {
        return aiContext->positionCandidateCount;
    }
    *(Pr *)(candidateRecord + 4) = *(Pr *)gridCellRecord;
    *(Pr *)(candidateRecord + 6) = *(Pr *)(gridCellRecord + 2);
    candidateRecord[6] = candidateScore;
    candidateRecord[7] = Rand_NextU32(0);
    candidateRecord[2] = targetFootprintTile->x;
    candidateRecord[3] = targetFootprintTile->y;
    candidateRecord[0] = candidateActorTile->x;
    candidateRecord[1] = candidateActorTile->y;
next:
    candidateTileIndex++;
jc:
    if (candidateTileIndex < candidateTileCount) goto jb;
    targetFootprintTileIndex++;
kc:
    if (targetFootprintTileIndex < targetFootprintTileCount) goto kb;
    return aiContext->positionCandidateCount;
}
