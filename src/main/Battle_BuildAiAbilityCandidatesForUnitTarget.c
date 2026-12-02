#include "item_data.h"
#include "battle_context.h"

typedef struct { u8 x, y; } TileCoordinateBytePair;
#include "battle_action.h"

extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern s32 Unit_GetFootprintTiles(u8 *tilePairsOut, u32 unit, u32 anchorTileX, u32 anchorTileY);
extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, u32 weaponItemId, u32 abilityId, u32 flags, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern s32 Battle_CheckAbilityPlacementTile(u32 unit, u32 abilityId, u32 tileX, u32 tileY);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *unitActor, u32 tileX, u32 tileY, u32 searchCostLimit);
extern s32 Unit_FootprintIntersectsTileList(u8 *tilePairs, s32 tileCount, u32 unit);
extern s32 Battle_UsesItemArcTargetResolution(u32 weaponItemId, u32 abilityId);
extern s32 Battle_ScoreAiAbilityFootprint(void *aiContext, u8 *affectedTilePairs, s32 affectedTileCount, u32 abilityId, u32 candidateTileX, u32 candidateTileY, u32 footprintReferenceUnit);
extern UnitAiGridCell *Battle_GetAiGridCellRecord(UnitAiRuntime *aiContext, u32 tileX, u32 tileY);
extern UnitAiPositionCandidate *Battle_AllocateAiPositionCandidate(UnitAiRuntime *aiContext);
extern u32 Rand_NextU32(u32 a);

#pragma opt_strength_reduction off
s32 Battle_BuildAiAbilityCandidatesForUnitTarget(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit, s32 searchCostLimitOverride)
{
    s32 candidateTileIndex;
    s32 affectedTileCount;
    s32 targetFootprintTileCount;
    TileCoordinateBytePair targetFootprintTiles[10];
    UnitAiGridCell *gridCellRecord;
    u32 searchCostLimit;
    UnitAiPositionCandidate *candidateRecord;
    BattleTileArcResult arcResult;
    s32 targetAnchorTileX;
    s32 candidateScore;
    s32 targetFootprintTileIndex;
    TileCoordinateBytePair *candidateActorTile;
    u32 weaponItemId;
    u8 *actingUnitActor;
    TileCoordinateBytePair *targetFootprintTile;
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
    actingUnitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, aiContext->actingUnit);
    targetAnchorTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    targetAnchorTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    targetFootprintTileCount = Unit_GetFootprintTiles((u8 *)targetFootprintTiles, targetUnit, targetAnchorTileX & 0xff, targetAnchorTileY & 0xff);
    weaponItemId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
    affectedTiles = aiContext->tileWorkspace + 0x800;
    candidateActorTiles = aiContext->tileWorkspace;
    targetFootprintTileIndex = 0;
    goto kc;
kb:
    targetFootprintTile = &targetFootprintTiles[targetFootprintTileIndex];
    candidateTileCount = Battle_BuildAbilityTileList(candidateActorTiles, aiContext->actingUnit, weaponItemId, abilityId, 0x10, targetFootprintTile->x, targetFootprintTile->y, (s8)targetFootprintTile->x, (s8)targetFootprintTile->y);
    candidateTileIndex = 0;
    goto jc;
jb:
    candidateActorTile = &((TileCoordinateBytePair *)candidateActorTiles)[candidateTileIndex];
    if (Battle_CheckAbilityPlacementTile(aiContext->actingUnit, abilityId, ((TileCoordinateBytePair *)candidateActorTiles)[candidateTileIndex].x, candidateActorTile->y) == 0) goto next;
    if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, candidateActorTile->x, candidateActorTile->y, searchCostLimit) == 0) goto next;
    affectedTileCount = Battle_BuildAbilityTileList(affectedTiles, aiContext->actingUnit, weaponItemId, abilityId, 1, candidateActorTile->x, candidateActorTile->y, (s8)targetFootprintTile->x, (s8)targetFootprintTile->y);
    if (Unit_FootprintIntersectsTileList(affectedTiles, affectedTileCount, targetUnit) == 0) goto next;
    if (Battle_UsesItemArcTargetResolution(weaponItemId, abilityId) != 0) {
        ItemDataRecord *weaponRecord = ItemData_GetRecord(weaponItemId);
        if (BattleVisual_BuildTileToTileArc(aiContext->actingUnit, targetUnit, candidateActorTile->x, candidateActorTile->y, targetFootprintTile->x, targetFootprintTile->y, weaponRecord->unk_05, &arcResult, 0) == 0) goto next;
        if (arcResult.hitUnit != targetUnit) goto next;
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
    *(TileCoordinateBytePair *)&candidateRecord->primaryInfluence = *(TileCoordinateBytePair *)&gridCellRecord->primaryInfluence;
    *(TileCoordinateBytePair *)&candidateRecord->score = *(TileCoordinateBytePair *)&gridCellRecord->targetTileScore;
    candidateRecord->score = candidateScore;
    candidateRecord->randomKey = Rand_NextU32(0);
    candidateRecord->targetTileX = targetFootprintTile->x;
    candidateRecord->targetTileY = targetFootprintTile->y;
    candidateRecord->originTileX = candidateActorTile->x;
    candidateRecord->originTileY = candidateActorTile->y;
next:
    candidateTileIndex++;
jc:
    if (candidateTileIndex < candidateTileCount) goto jb;
    targetFootprintTileIndex++;
kc:
    if (targetFootprintTileIndex < targetFootprintTileCount) goto kb;
    return aiContext->positionCandidateCount;
}
