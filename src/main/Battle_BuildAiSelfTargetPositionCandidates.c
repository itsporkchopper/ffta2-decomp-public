#include "types.h"

typedef struct { u8 tileX, tileY; } AiSelfTargetTilePair;
typedef struct { u32 actingUnit; u8 pad4[4]; u8 gridWidthTiles; u8 gridHeightTiles; u8 pad[0x1084 - 0xa]; s32 positionCandidateCount; } AiSelfTargetPositionContextPrefixView;
typedef struct { u8 pad[0x10]; u32 targetUnit; } AiSelfTargetActionCandidatePrefixView;
typedef struct { u16 tileIndices[0x400]; u16 tileCount; } AiSelfTargetTileIndexList;

extern void *__alloca(u32 byteCount);
extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorContext, u32 unit);
extern s32 Battle_IsTileAllowedForCollection(u8 tileX, u8 tileY);
extern s32 Battle_FindFirstAiActionCandidateByAbility(AiSelfTargetPositionContextPrefixView *aiContext, u32 abilityId);
extern AiSelfTargetActionCandidatePrefixView *Battle_GetAiActionCandidateByIndex(AiSelfTargetPositionContextPrefixView *aiContext, s32 candidateIndex);
extern s32 Battle_FindNextAiActionCandidateByAbility(AiSelfTargetPositionContextPrefixView *aiContext, s32 previousCandidateIndex, u32 abilityId);
extern s32 Battle_CollectAiAbilityTilesForUnitFootprint(AiSelfTargetPositionContextPrefixView *aiContext, u8 *tilePairsOut, u32 tileCapacity, u32 footprintUnit, u32 abilityId, u32 anchorTileX, u32 anchorTileY);
extern void Battle_ApplyAiTargetEligibilityToPositionGrid(AiSelfTargetPositionContextPrefixView *aiContext, s8 *eligibilityGrid, u32 targetUnit, u32 abilityId, u8 *tilePairs, s32 tileCount);
extern AiSelfTargetTileIndexList *Battle_GetAiTargetTileIndexList(AiSelfTargetPositionContextPrefixView *aiContext);
extern s32 _s32_div_f(s32 a, s32 b);
extern u8 *Battle_GetAiGridCellRecord(AiSelfTargetPositionContextPrefixView *aiContext, u8 tileX, u8 tileY);
extern s32 Array_ReadSignedByteGridCell(AiSelfTargetPositionContextPrefixView *aiContext, s8 *gridBytes, u8 tileX, u8 tileY);
extern u32 Array_GetSortedGridCoordinates(AiSelfTargetPositionContextPrefixView *aiContext, s32 tileListIndex, u8 *tileXOut, u8 *tileYOut);
extern s32 Battle_CheckAbilityPlacementTile(u32 unit, u32 abilityId, u32 tileX, u32 tileY);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *unitActor, s32 tileX, s32 tileY, u32 searchNodeValueLimit);
extern s32 Battle_ScoreAiAbilityFootprint(void *s, u8 *base, u32 n, u32 b, u32 x, u32 y, u32 z);
extern u8 *Battle_AllocateAiPositionCandidate(AiSelfTargetPositionContextPrefixView *aiContext);
extern u32 Rand_NextU32(u32 a);

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
s32 Battle_BuildAiSelfTargetPositionCandidates(AiSelfTargetPositionContextPrefixView *aiContext, u32 abilityId, s32 searchNodeValueLimitOverride, s32 gridTileX)
{
    s32 ij;
    s32 originTileCount;
    u8 targetEligibilityValue;
    u8 *tilePairsScratch;
    s32 gridCellCount;
    AiSelfTargetTileIndexList *targetTileIndexList;
    u8 *actingUnitActor;
    s32 searchNodeValueLimit;
    u8 targetTileX;
    u8 targetTileY;
    s8 *eligibilityGrid;
    u16 *tileCountPointer;
    s32 gridTileY;

    if (searchNodeValueLimitOverride >= 0) {
        searchNodeValueLimit = searchNodeValueLimitOverride & 0xff;
    } else {
        searchNodeValueLimit = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x34) & 0xff;
    }
    actingUnitActor = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, aiContext->actingUnit);
    gridCellCount = (s16)aiContext->gridWidthTiles * (s16)aiContext->gridHeightTiles;
    eligibilityGrid = (s8 *)__alloca(gridCellCount);
    {
        u8 gridRowByte;
        gridTileY = 0;
        goto yc;
    yb:
        gridTileX = 0;
        gridRowByte = gridTileY & 0xff;
        goto xc;
    xb:
        if (Battle_IsTileAllowedForCollection(gridTileX, gridRowByte) != 0) {
            eligibilityGrid[(u16)(aiContext->gridWidthTiles * gridRowByte + (gridTileX & 0xff))] = 1;
        } else {
            eligibilityGrid[(u16)(aiContext->gridWidthTiles * gridRowByte + (gridTileX & 0xff))] = -1;
        }
        gridTileX++;
    xc:
        if (gridTileX < aiContext->gridWidthTiles) goto xb;
        gridTileY++;
    yc:
        if (gridTileY < aiContext->gridHeightTiles) goto yb;
    }
    *(volatile s32 *)&aiContext->positionCandidateCount = 0;
    tilePairsScratch = (u8 *)aiContext + 8 + 0x10000;
    {
        AiSelfTargetActionCandidatePrefixView *actionCandidate;
        s32 actionCandidateIndex;
        u32 targetUnit;
        s32 targetAnchorTileX;
        actionCandidateIndex = Battle_FindFirstAiActionCandidateByAbility(aiContext, abilityId);
        goto kc;
    kb:
        actionCandidate = Battle_GetAiActionCandidateByIndex(aiContext, actionCandidateIndex);
        targetUnit = actionCandidate->targetUnit;
        if (targetUnit != aiContext->actingUnit) {
            s32 targetAnchorTileY;
            s32 collectedTileCount;
            targetAnchorTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
            targetAnchorTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
            collectedTileCount = Battle_CollectAiAbilityTilesForUnitFootprint(aiContext, tilePairsScratch, 0x200, actionCandidate->targetUnit, abilityId, targetAnchorTileX & 0xff, targetAnchorTileY & 0xff);
            Battle_ApplyAiTargetEligibilityToPositionGrid(aiContext, eligibilityGrid, actionCandidate->targetUnit, abilityId, tilePairsScratch, collectedTileCount);
        }
        actionCandidateIndex = Battle_FindNextAiActionCandidateByAbility(aiContext, actionCandidateIndex, abilityId);
    kc:
        if (actionCandidateIndex >= 0) goto kb;
    }
    {
        s32 gridWidth;
        u8 *eligibleGridCell;
        targetTileIndexList = Battle_GetAiTargetTileIndexList(aiContext);
        tileCountPointer = &targetTileIndexList->tileCount;
        ij = 0;
        *tileCountPointer = 0;
        goto ic;
    ib:
        if (eligibilityGrid[ij] > 0) {
            gridWidth = aiContext->gridWidthTiles;
            gridTileY = (u8)(ij / gridWidth);
            gridTileX = (u8)(ij % gridWidth);
            if (gridWidth > gridTileX && aiContext->gridHeightTiles > gridTileY) {
                targetTileIndexList->tileIndices[targetTileIndexList->tileCount++] = ij;
                eligibleGridCell = Battle_GetAiGridCellRecord(aiContext, gridTileX, gridTileY);
                eligibleGridCell[2] = Array_ReadSignedByteGridCell(aiContext, eligibilityGrid, gridTileX, gridTileY);
            }
        }
        ij++;
    ic:
        if (ij < gridCellCount) goto ib;
    }
    {
        u8 *positionCandidate;
        u8 *originGridCell;
        s32 originTileIndex;
        AiSelfTargetTilePair *originTile;
        ij = 0;
        goto jc;
    jb:
        Array_GetSortedGridCoordinates(aiContext, ij, &targetTileX, &targetTileY);
        originTileCount = Battle_CollectAiAbilityTilesForUnitFootprint(aiContext, tilePairsScratch, 0x200, aiContext->actingUnit, abilityId, targetTileX, targetTileY);
        targetEligibilityValue = Array_ReadSignedByteGridCell(aiContext, eligibilityGrid, targetTileX, targetTileY);
        originTileIndex = 0;
        goto mc;
    mb:
        originTile = &((AiSelfTargetTilePair *)tilePairsScratch)[originTileIndex];
        if (Battle_CheckAbilityPlacementTile(aiContext->actingUnit, abilityId, ((AiSelfTargetTilePair *)tilePairsScratch)[originTileIndex].tileX, originTile->tileY) == 0) goto mnext;
        if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, (s8)originTile->tileX, (s8)originTile->tileY, searchNodeValueLimit) == 0) goto mnext;
        originGridCell = Battle_GetAiGridCellRecord(aiContext, originTile->tileX, originTile->tileY);
        positionCandidate = Battle_AllocateAiPositionCandidate(aiContext);
        if (positionCandidate == 0) {
            return aiContext->positionCandidateCount;
        }
        { u8 a = originGridCell[0], b = originGridCell[1]; positionCandidate[4] = a; positionCandidate[5] = b; }
        { u8 a = originGridCell[2], b = originGridCell[3]; positionCandidate[6] = a; positionCandidate[7] = b; }
        positionCandidate[6] = targetEligibilityValue;
        positionCandidate[7] = Rand_NextU32(0);
        positionCandidate[2] = targetTileX;
        positionCandidate[3] = targetTileY;
        positionCandidate[0] = originTile->tileX;
        positionCandidate[1] = originTile->tileY;
    mnext:
        originTileIndex++;
    mc:
        if (originTileIndex < originTileCount) goto mb;
        ij++;
    jc:
        if (ij < targetTileIndexList->tileCount) goto jb;
    }
    return aiContext->positionCandidateCount;
}
