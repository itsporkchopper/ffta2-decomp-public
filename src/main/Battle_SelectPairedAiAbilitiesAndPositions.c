#include "battle_slot.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#include "battle_action.h"
typedef struct { u8 tileX, tileY; } PairedAiTilePair;
typedef struct { u32 selectionResult; u8 targetTileX, targetTileY, originTileX, originTileY, fallbackDestinationX, fallbackDestinationY, pa, pb; } PairedAiPositionSelectionResultView;
extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
extern s32 Ability_IsKindTen(u32 abilityId);
extern u8 *Unit_GetProperty(u32 unit, s32 propertyId);
extern void Battle_ToggleAiWorkingListBank(UnitAiRuntime *aiContext);
extern UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *aiContext);
extern void List_RemoveAllAndUpdateHead(UnitAiAbilityList *listHeadAddress);
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern s32 Battle_BuildUnitAiAbilityEvaluationRecords(u32 unit, UnitAiAbilityRecord *recordsOut, s32 recordCapacity, s32 applyRestrictedAbilityFilter, s32 addSearchNodeValueLimit, u16 *abilityEvaluationFlagsOut);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Battle_BuildFilteredAiAbilityList(UnitAiRuntime *aiContext, s32 filterOptions);
extern s32 Unit_TestFlag(u32 unit, s32 flagIndex);
extern s32 Battle_BuildAiActionCandidatesForUnits(UnitAiRuntime *aiContext, s32 targetFilterMask, s32 invertComparisonResult, s32 randomizeComparisonResult, u32 comparisonReferenceUnit);
extern void Battle_ScoreAndSortAiActionCandidates(UnitAiRuntime *aiContext, s32 scoreModeAndFlags);
extern s32 Battle_SelectAiActionAbilityAndPosition(UnitAiRuntime *aiContext, s32 primarySortMode, s32 secondarySortMode, s32 candidateLimit, u16 *abilityIdOut, u8 *targetTileOut, u8 *originOrFallbackTileOut);
extern s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(UnitAiRuntime *aiContext, s32 abilityId, s32 targetUnit, s32 primarySortMode, s32 secondarySortMode, u8 *targetTileOut, u8 *originTileOut, u8 *currentOriginTile, u8 *fallbackDestinationTile);
s32 Battle_SelectPairedAiAbilitiesAndPositions(UnitAiRuntime *aiContext, s32 scoreModeAndFlags, s32 primarySortMode, s32 secondarySortMode, u16 *firstAbilityIdOut, u16 *secondAbilityIdOut, u8 *firstTargetTileOut, u8 *firstOriginOrFallbackTileOut, u8 *secondTargetTileOut, u8 *secondCandidateLimitCarrier)
{
    UnitAiPairedAbility *pairedAbilityEntries;
    s32 pairedSelectionResult;
    BattleSlot *originalUnitBattleSlot;
    PairedAiPositionSelectionResultView *positionResult;
    u8 savedOriginTile[2];
    s32 secondSelectionResult;
    u16 abilityEvaluationFlags;
    s32 pairedAbilityIndex;
    u32 savedAiControlFlags;
    UnitAiPairedAbility *pairedAbilityEntry;
    u32 originalActingUnit;
    AiActionCandidate *actionCandidate;
    UnitAiPairedAbility *appendedPairedAbilityEntry;
    PairedAiPositionSelectionResultView positionResults[12];
    *firstAbilityIdOut = *secondAbilityIdOut = 0;
    aiContext->pairedAbilityCount = 0;
    actionCandidate = Battle_GetCurrentAiActionList(aiContext)->head;
    goto c1;
b1:
    if (Ability_IsKindTen(actionCandidate->abilityId) != 0) {
        pairedAbilityIndex = (aiContext->pairedAbilityCount)++;
        appendedPairedAbilityEntry = aiContext->pairedAbilities + pairedAbilityIndex;
        appendedPairedAbilityEntry->unit = actionCandidate->targetUnit;
        appendedPairedAbilityEntry->abilityId = actionCandidate->abilityId;
    }
    actionCandidate = actionCandidate->next;
c1:
    if (actionCandidate != 0) goto b1;
    savedOriginTile[0] = aiContext->sourceTileX;
    pairedAbilityIndex = 0;
    pairedSelectionResult = 0;

    savedOriginTile[1] = aiContext->sourceTileY;
    goto c2;
b2:
    positionResult = &positionResults[pairedAbilityIndex];
    positionResult->fallbackDestinationX = positionResult->fallbackDestinationY = 0xff;
    pairedAbilityEntry = &aiContext->pairedAbilities[pairedAbilityIndex];
    positionResult->selectionResult = Battle_SelectAiAbilityTargetPositionAndMarkFailure(aiContext, pairedAbilityEntry->abilityId, pairedAbilityEntry->unit, primarySortMode, secondarySortMode, firstTargetTileOut ? &positionResult->targetTileX : 0, firstTargetTileOut ? &positionResult->originTileX : 0, savedOriginTile, &positionResult->fallbackDestinationX);
    pairedAbilityIndex++;
c2:
    if (pairedAbilityIndex < aiContext->pairedAbilityCount) goto b2;
    savedAiControlFlags = aiContext->controlFlags;
    if ((savedAiControlFlags & 1) == 0) {
        if (firstOriginOrFallbackTileOut == 0) goto r0;
        if ((savedAiControlFlags & 2) == 0) goto r0;
        pairedAbilityIndex = 0;
        goto c3;
    b3:
        positionResult = &positionResults[pairedAbilityIndex];
        if (positionResult->selectionResult == 1 || positionResult->selectionResult == 3) {
            if (positionResult->fallbackDestinationX != 0xff) {
                *(PairedAiTilePair *)firstOriginOrFallbackTileOut = *(PairedAiTilePair *)&positionResult->fallbackDestinationX;
                return 3;
            }
        }
        pairedAbilityIndex++;
    c3:
        if (pairedAbilityIndex < aiContext->pairedAbilityCount) goto b3;
    r0:
        return 0;
    }
    aiContext->controlFlags = 1;
    originalActingUnit = aiContext->actingUnit;
    originalUnitBattleSlot = (BattleSlot *)Unit_GetProperty(originalActingUnit, 1);
    Battle_ToggleAiWorkingListBank(aiContext);
    pairedAbilityEntries = aiContext->pairedAbilities;
    pairedAbilityIndex = 0;
    goto c4;
b4:
    pairedAbilityEntry = &pairedAbilityEntries[pairedAbilityIndex];
    positionResult = &positionResults[pairedAbilityIndex];
    List_RemoveAllAndUpdateHead(Battle_GetCurrentAiAbilityList(aiContext));
    MI_CpuFill8(Battle_GetCurrentAiActionList(aiContext), 0, 0x6c08);
    Battle_GetCurrentAiAbilityList(aiContext)->abilityRecordCount = Battle_BuildUnitAiAbilityEvaluationRecords(pairedAbilityEntries[pairedAbilityIndex].unit, Battle_GetCurrentAiAbilityList(aiContext)->records, 0x20, 1, 0, &abilityEvaluationFlags);
    aiContext->actingUnit = pairedAbilityEntries[pairedAbilityIndex].unit;
    aiContext->sourceTileX = Unit_GetBattleSlotProperty(pairedAbilityEntries[pairedAbilityIndex].unit, 0x2e);
    aiContext->sourceTileY = Unit_GetBattleSlotProperty(pairedAbilityEntries[pairedAbilityIndex].unit, 0x2f);
    secondSelectionResult = 0;
    switch (positionResults[pairedAbilityIndex].selectionResult) {
    case 1:
        originalUnitBattleSlot->tileX = positionResult->originTileX;
        originalUnitBattleSlot->tileY = positionResult->originTileY;
    case 2:
        if (Battle_BuildFilteredAiAbilityList(aiContext, 0) <= 0) goto nx;
        if (Battle_BuildAiActionCandidatesForUnits(aiContext, 3, Unit_TestFlag(originalActingUnit, 0x1e), Unit_TestFlag(originalActingUnit, 0x1d), originalActingUnit) <= 0) goto nx;
        Battle_ScoreAndSortAiActionCandidates(aiContext, 0);
        Battle_ScoreAndSortAiActionCandidates(aiContext, scoreModeAndFlags);
        secondSelectionResult = Battle_SelectAiActionAbilityAndPosition(aiContext, primarySortMode, secondarySortMode, (s32)secondCandidateLimitCarrier, secondAbilityIdOut, secondTargetTileOut, 0);
    }
    if (secondSelectionResult != 2) goto nx;
    pairedSelectionResult = positionResult->selectionResult;
    if (pairedSelectionResult == 2) {
        *(PairedAiTilePair *)firstTargetTileOut = *(PairedAiTilePair *)&positionResult->targetTileX;
        *firstAbilityIdOut = pairedAbilityEntry->abilityId;
    }
    if (pairedSelectionResult == 1) {
        *(PairedAiTilePair *)firstTargetTileOut = *(PairedAiTilePair *)&positionResult->targetTileX;
        *(PairedAiTilePair *)firstOriginOrFallbackTileOut = *(PairedAiTilePair *)&positionResult->originTileX;
        *firstAbilityIdOut = pairedAbilityEntry->abilityId;
    }
    if (pairedSelectionResult > 0) goto done;
nx:
    pairedAbilityIndex++;
c4:
    if (pairedAbilityIndex < aiContext->pairedAbilityCount) goto b4;
done:
    Battle_ToggleAiWorkingListBank(aiContext);
    originalUnitBattleSlot->tileX = savedOriginTile[0];
    originalUnitBattleSlot->tileY = savedOriginTile[1];
    aiContext->actingUnit = originalActingUnit;
    aiContext->sourceTileX = savedOriginTile[0];
    aiContext->sourceTileY = savedOriginTile[1];
    aiContext->controlFlags = savedAiControlFlags;
    if (pairedSelectionResult == 0 && firstOriginOrFallbackTileOut != 0 && (aiContext->controlFlags & 2)) {
        pairedAbilityIndex = 0;
        goto c5;
    b5:
        positionResult = &positionResults[pairedAbilityIndex];
        if (positionResult->selectionResult == 1 || positionResult->selectionResult == 3) {
            if (positionResult->fallbackDestinationX != 0xff) {
                *(PairedAiTilePair *)firstOriginOrFallbackTileOut = *(PairedAiTilePair *)&positionResult->fallbackDestinationX;
                return 3;
            }
        }
        pairedAbilityIndex++;
    c5:
        if (pairedAbilityIndex < aiContext->pairedAbilityCount) goto b5;
    }
    return pairedSelectionResult;
}
