#include "types.h"

typedef struct { u8 tileX, tileY; } TileCoordinateBytePair;
typedef struct { u32 actingUnit; u8 pad4[4]; u8 mapWidthTiles; u8 mapHeightTiles; u8 pad[0x1084 - 0xa]; s32 positionCandidateCount; } AiAbilityPositionContextPrefixView;
typedef struct { u8 pad[0x20]; u32 candidateFlags; } AiAbilityPositionCandidateFlagsPrefixView;

extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern s32 Unit_GetFootprintTiles(u8 *tileCoordinatesOut, u32 unit, u32 anchorTileX, u32 anchorTileY);
extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, u32 weaponId, u32 abilityId, u32 flags, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern s32 Battle_CheckAbilityPlacementTile(u32 unit, u32 abilityId, u32 tileX, u32 tileY);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *unitActor, u32 tileX, u32 tileY, u32 searchNodeValueLimit);
extern s32 Unit_FootprintIntersectsTileList(u8 *tilePairs, s32 tileCount, u32 unit);
extern AiAbilityPositionCandidateFlagsPrefixView *Battle_FindAiAbilityUnitRecord(AiAbilityPositionContextPrefixView *aiContext, u32 abilityId, u32 targetUnit);
extern s32 Battle_IsAiAbilityTargetRecordAllowed(AiAbilityPositionContextPrefixView *aiContext, u32 abilityId, u32 targetUnit, AiAbilityPositionCandidateFlagsPrefixView *abilityUnitRecord);
extern s32 Battle_ScoreAiAbilityFootprint(void *aiContext, u8 *affectedTilePairs, s32 affectedTileCount, u32 abilityId, u32 candidateTileX, u32 candidateTileY, u32 footprintReferenceUnit);
extern u8 *Battle_GetAiGridCellRecord(AiAbilityPositionContextPrefixView *aiContext, u32 tileX, u32 tileY);
extern u8 *Battle_AllocateAiPositionCandidate(AiAbilityPositionContextPrefixView *aiContext);
extern u32 Rand_NextU32(u32 a);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 Battle_BuildAiAbilityPositionCandidates(AiAbilityPositionContextPrefixView *aiContext, u32 abilityId, u32 targetUnit, s32 searchNodeValueLimitOverride)
{
    u8 *workspaceBase;
    s32 targetFootprintIndex;
    s32 sourceTileIndex;
    s32 targetAnchorTileY;
    TileCoordinateBytePair targetFootprintTiles[10];
    s32 targetTileCount;
    s32 preliminaryFootprintScore;
    s32 targetTileIndex;
    s32 affectedTileCount;
    s32 sourceTileCount;
    TileCoordinateBytePair *targetFootprintTile;
    s32 targetAnchorTileX;
    s32 sourceFootprintScore;
    u8 *sourceTilePairs;
    u8 *targetTilePairs;
    u8 *gridCellRecord;
    TileCoordinateBytePair *candidateTargetTile;
    u32 weaponId;
    u8 *positionCandidate;
    AiAbilityPositionCandidateFlagsPrefixView *abilityUnitRecord;
    s32 targetFootprintCount;
    u8 searchNodeValueLimit;
    s32 selfTargetRecordAllowed;
    TileCoordinateBytePair *candidateSourceTile;
    u8 *actingUnitActor;

    abilityUnitRecord = Battle_FindAiAbilityUnitRecord(aiContext, abilityId, targetUnit);
    if (abilityUnitRecord == 0) {
        return 0;
    }
    if (abilityUnitRecord->candidateFlags & 0x200) {
        return 0;
    }
    if (abilityUnitRecord->candidateFlags & 0x108) {
        return 0;
    }
    weaponId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
    aiContext->positionCandidateCount = 0;
    if (searchNodeValueLimitOverride >= 0) {
        searchNodeValueLimit = searchNodeValueLimitOverride & 0xff;
    } else {
        searchNodeValueLimit = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x34) & 0xff;
    }
    actingUnitActor = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, aiContext->actingUnit);
    targetAnchorTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    targetAnchorTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    targetFootprintCount = Unit_GetFootprintTiles((u8 *)targetFootprintTiles, targetUnit, targetAnchorTileX & 0xff, targetAnchorTileY & 0xff);
    workspaceBase = (u8 *)aiContext + 8;
    sourceTilePairs = workspaceBase + 0x10000;
    targetTilePairs = workspaceBase + 0x10800;
    targetFootprintIndex = 0;
    goto kc;
kb:
    targetFootprintTile = &targetFootprintTiles[targetFootprintIndex];
    if (aiContext->actingUnit == targetUnit) {
        targetTileCount = Battle_BuildAbilityTileList(targetTilePairs, aiContext->actingUnit, weaponId, abilityId, 0, targetFootprintTile->tileX, targetFootprintTile->tileY, (s8)targetFootprintTile->tileX, (s8)targetFootprintTile->tileY);
    } else {
        targetTileCount = Battle_BuildAbilityTileList(targetTilePairs, aiContext->actingUnit, weaponId, abilityId, 0x11, targetFootprintTile->tileX, targetFootprintTile->tileY, (s8)targetFootprintTile->tileX, (s8)targetFootprintTile->tileY);
    }
    targetTileIndex = 0;
    goto jc;
jb:
    candidateTargetTile = &((TileCoordinateBytePair *)targetTilePairs)[targetTileIndex];
    affectedTileCount = Battle_BuildAbilityTileList(workspaceBase + 0x10c00, aiContext->actingUnit, weaponId, abilityId, 0x11, candidateTargetTile->tileX, candidateTargetTile->tileY, (s8)candidateTargetTile->tileX, (s8)candidateTargetTile->tileY);
    if (Unit_FootprintIntersectsTileList(workspaceBase + 0x10c00, affectedTileCount, targetUnit) == 0) goto jnext;
    selfTargetRecordAllowed = 0;
    if (aiContext->actingUnit == targetUnit) {
        selfTargetRecordAllowed = Battle_IsAiAbilityTargetRecordAllowed(aiContext, abilityId, targetUnit, abilityUnitRecord);
    }
    if (selfTargetRecordAllowed != 0) {
        preliminaryFootprintScore = Battle_ScoreAiAbilityFootprint(aiContext, workspaceBase + 0x10c00, affectedTileCount, abilityId, candidateTargetTile->tileX, candidateTargetTile->tileY, aiContext->actingUnit);
    } else {
        preliminaryFootprintScore = Battle_ScoreAiAbilityFootprint(aiContext, workspaceBase + 0x10c00, affectedTileCount, abilityId, 0xff, 0xff, 0);
    }
    if (preliminaryFootprintScore == 0) goto jnext;
    sourceTileCount = Battle_BuildAbilityTileList(sourceTilePairs, aiContext->actingUnit, weaponId, abilityId, 0x10, candidateTargetTile->tileX, candidateTargetTile->tileY, (s8)candidateTargetTile->tileX, (s8)candidateTargetTile->tileY);
    sourceTileIndex = 0;
    goto ic;
ib:
    candidateSourceTile = &((TileCoordinateBytePair *)sourceTilePairs)[sourceTileIndex];
    if (Battle_CheckAbilityPlacementTile(aiContext->actingUnit, abilityId, ((TileCoordinateBytePair *)sourceTilePairs)[sourceTileIndex].tileX, candidateSourceTile->tileY) == 0) goto inext;
    if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, candidateSourceTile->tileX, candidateSourceTile->tileY, searchNodeValueLimit) == 0) goto inext;
    sourceFootprintScore = Battle_ScoreAiAbilityFootprint(aiContext, workspaceBase + 0x10c00, affectedTileCount, abilityId, candidateSourceTile->tileX, candidateSourceTile->tileY, aiContext->actingUnit);
    if (sourceFootprintScore == 0) goto inext;
    if (sourceFootprintScore > 0xff) sourceFootprintScore = 0xff;
    if (sourceFootprintScore < 0) sourceFootprintScore = 0;
    gridCellRecord = Battle_GetAiGridCellRecord(aiContext, candidateSourceTile->tileX, candidateSourceTile->tileY);
    positionCandidate = Battle_AllocateAiPositionCandidate(aiContext);
    if (positionCandidate == 0) {
        return aiContext->positionCandidateCount;
    }
    *(TileCoordinateBytePair *)(positionCandidate + 4) = *(TileCoordinateBytePair *)gridCellRecord;
    *(TileCoordinateBytePair *)(positionCandidate + 6) = *(TileCoordinateBytePair *)(gridCellRecord + 2);
    positionCandidate[6] = sourceFootprintScore;
    positionCandidate[7] = Rand_NextU32(0);
    positionCandidate[2] = candidateTargetTile->tileX;
    positionCandidate[3] = candidateTargetTile->tileY;
    positionCandidate[0] = candidateSourceTile->tileX;
    positionCandidate[1] = candidateSourceTile->tileY;
inext:
    sourceTileIndex++;
ic:
    if (sourceTileIndex < sourceTileCount) goto ib;
jnext:
    targetTileIndex++;
jc:
    if (targetTileIndex < targetTileCount) goto jb;
    targetFootprintIndex++;
kc:
    if (targetFootprintIndex < targetFootprintCount) goto kb;
    return aiContext->positionCandidateCount;
}
