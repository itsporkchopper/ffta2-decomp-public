#include "ability_data.h"
#pragma opt_propagation off
#include "battle_action.h"
extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
extern s32 Battle_ReadAiActionCandidate(UnitAiRuntime *aiContext, s32 candidateIndex, u32 *targetUnitOut, u16 *abilityIdOut);
extern s32 Battle_FindReachableSortedGridDestination(UnitAiRuntime *aiContext, s32 sortMode, s32 searchNodeValueCap, u8 *destinationTileOut);
extern s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(UnitAiRuntime *aiContext, s32 abilityId, s32 targetUnit, s32 primarySortMode, s32 secondarySortMode, u8 *targetTileOut, u8 *originTileOut, u8 *currentOriginTile, u8 *fallbackDestinationTile);
s32 Battle_SelectAiActionAbilityAndPosition(UnitAiRuntime *aiContext, s32 primarySortMode, s32 secondarySortMode, s32 candidateLimit, u16 *abilityIdOut, u8 *targetTileOutInput, u8 *originOrFallbackTileOut)
{
    struct { u8 originAndFallbackTiles[4]; u16 abilityId; u32 targetUnit; } candidateState;
    u8 *targetTileOut;
    s32 i;
    AiActionList *actionList;
    s32 evaluatedCandidateCount;
    s32 selectionResult;
    AbilityDataRecord *abilityData;
    u8 *originOrFallbackTile = originOrFallbackTileOut;
    u32 unsetTileCoordinate;
    candidateState.originAndFallbackTiles[0] = aiContext->sourceTileX;
    candidateState.originAndFallbackTiles[1] = aiContext->sourceTileY;
    unsetTileCoordinate = 0xff;
    candidateState.originAndFallbackTiles[3] = unsetTileCoordinate;
    candidateState.originAndFallbackTiles[2] = unsetTileCoordinate;
    actionList = Battle_GetCurrentAiActionList(aiContext);
    evaluatedCandidateCount = i = 0;
    targetTileOut = targetTileOutInput;
    goto cd;
bd:
    if (Battle_ReadAiActionCandidate(aiContext, i, &candidateState.targetUnit, &candidateState.abilityId) <= 0) goto nx;
    abilityData = AbilityData_GetRecord(candidateState.abilityId);
    if (candidateState.targetUnit == aiContext->actingUnit) {
        if (((abilityData->flags.word << 30) >> 31) == 0) goto nx;
    }
    if (evaluatedCandidateCount >= candidateLimit) {
        if (candidateState.originAndFallbackTiles[2] != 0xff) goto end;
        if ((aiContext->controlFlags & 2) == 0) goto end;
        if (originOrFallbackTile != 0) {
            if (Battle_FindReachableSortedGridDestination(aiContext, secondarySortMode, 0xff, originOrFallbackTile) != 0) return 3;
        }
        return 0;
    }
    evaluatedCandidateCount++;
    selectionResult = Battle_SelectAiAbilityTargetPositionAndMarkFailure(aiContext, candidateState.abilityId, candidateState.targetUnit, primarySortMode, secondarySortMode, targetTileOut, originOrFallbackTile, candidateState.originAndFallbackTiles, candidateState.originAndFallbackTiles + 2);
    if (selectionResult == -1) goto nx;
    if (selectionResult < -1) goto end;
    if (selectionResult != 1 && selectionResult != 2) goto nx;
    *abilityIdOut = candidateState.abilityId;
    return selectionResult;
nx:
    i++;
cd:
    if (i < actionList->linkedCandidateCount) goto bd;
end:
    if (candidateState.originAndFallbackTiles[0] == candidateState.originAndFallbackTiles[2] && candidateState.originAndFallbackTiles[1] == candidateState.originAndFallbackTiles[3]) return 0;
    if (candidateState.originAndFallbackTiles[2] != 0xff && (aiContext->controlFlags & 2) && originOrFallbackTile != 0) {
        u8 fallbackTileX = ((volatile u8 *)candidateState.originAndFallbackTiles)[2];
        u8 fallbackTileY = candidateState.originAndFallbackTiles[3];
        originOrFallbackTile[0] = fallbackTileX;
        originOrFallbackTile[1] = fallbackTileY;
        return 3;
    }
    return 0;
}
