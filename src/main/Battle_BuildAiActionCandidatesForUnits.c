#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct AiCandidateBuildRecordView {
    struct AiCandidateBuildRecordView *next; u8 pad4[0xc]; u32 targetUnit; u32 score; u32 evaluatedOutcomeFlags; u32 baselineOutcomeFlags; u32 candidateFlags;
    u16 abilityId; s16 averageHitChance; s16 targetPrimaryValueEstimate; s16 targetSecondaryValueEstimate; s16 selfPrimaryValueEstimate; s16 selfSecondaryValueEstimate; u8 pad30[0x18];
} AiCandidateBuildRecordView;
typedef struct { AiCandidateBuildRecordView *head; s16 linkedCandidateCount; s16 candidateRecordCount; AiCandidateBuildRecordView candidateRecords[1]; } AiCandidateBuildListPrefixView;
typedef struct AiCandidateBuildAbilityNodePrefixView { struct AiCandidateBuildAbilityNodePrefixView *next; u8 pad[0xc]; u16 abilityId; } AiCandidateBuildAbilityNodePrefixView;
typedef struct { AiCandidateBuildAbilityNodePrefixView *head; } AiCandidateBuildAbilityHeadView;
typedef struct { u32 actingUnit; u8 sourceTileX; u8 sourceTileY; u8 p6[4]; u16 fa; } AiCandidateBuildContextPrefixView;
typedef struct {
    u32 battleContext; u32 sourceUnit; u32 targetUnit; u16 abilityId; u16 reactionCheckAbilityId; u8 sourceTileX; u8 sourceTileY; u8 targetTileX; u8 targetTileY; u32 effectValueScaleFx12;
    u32 previewMode : 1; u32 b : 1; u32 selfEffectPass : 1; u32 d : 1; u32 e : 1; u32 pad : 4; u32 preserveComputedHitGate : 1;
} AiCandidateBuildEffectInputView;

extern AiCandidateBuildListPrefixView *Battle_GetCurrentAiActionList(AiCandidateBuildContextPrefixView *aiContext);
extern AiCandidateBuildAbilityHeadView *Battle_GetCurrentAiAbilityList(AiCandidateBuildContextPrefixView *aiContext);
extern s32 Unit_GetMaximumListedAbilityCost(u32 unit, AiCandidateBuildAbilityHeadView *abilityList);
extern AiCandidateBuildRecordView *List_Remove(AiCandidateBuildRecordView *head, AiCandidateBuildRecordView *node);
extern s32 Unit_TestFlag(u32 unit, u32 flagIndex);
extern s32 Unit_HasRecordedAiOutcomeAdjustmentRequest(u32 unit);
extern s32 Unit_IsAiRecordedOutcomeAdjustmentSuppressed(u32 unit);
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u32 Unit_HaveDifferentUnitFlagsBit0(u32 referenceUnit, u32 comparedUnit);
extern u32 Rand_NextU32(u32 a);
extern u32 Unit_GetSecondBattleRelationPartner(u32 unit);
extern AiCandidateBuildRecordView *Battle_FindAiAbilityUnitRecordInList(AiCandidateBuildListPrefixView *candidateList, u32 abilityId, u32 targetUnit);
extern s32 List_ContainsNode(AiCandidateBuildRecordView *head, AiCandidateBuildRecordView *node);
extern AiCandidateBuildRecordView *List_Prepend(AiCandidateBuildRecordView *head, AiCandidateBuildRecordView *node);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u32 Battle_GetContext(void);
extern u32 Battle_CalculateAbilityEffectResults(void *effectResultsOut, AiCandidateBuildEffectInputView *effectInput);
extern u32 BattleResult_CalculateOutcomeFlags(void *effectResults, u32 resultCount, u32 allowZeroHitChanceTotal);
extern s32 BattleResult_HasDispelOperationOutcome(void *effectResults, u32 resultCount);
extern s32 Unit_HasRecordedZeroHitChance(u32 unit);
extern u16 BattleResult_CalculateAverageHitChance(void *effectResults, u32 resultCount);
extern void Battle_ExcludeAiReflectedAbilityTarget(AiCandidateBuildContextPrefixView *aiContext, AiCandidateBuildRecordView *candidate, u32 unitComparisonResult);
extern void Battle_ApplyAiReactionAbilityFlags(AiCandidateBuildContextPrefixView *aiContext, AiCandidateBuildRecordView *candidate, u32 unitComparisonResult, void *effectResults, u32 resultCount);
extern s32 Ability_IsKindTen(u32 id);
extern void Battle_AccumulateAiEvaluationMasks(AiCandidateBuildRecordView *candidate, void *effectResults, u32 resultCount);
extern void BattleResult_SumTargetValueChanges(void *effectResults, u32 resultCount, s16 *primaryValueChangeOut, s16 *secondaryValueChangeOut);
extern void Battle_ReclassifyAiFilterModeOneCandidateOutcome(AiCandidateBuildContextPrefixView *a, AiCandidateBuildRecordView *candidate, u32 unitComparisonResult, u32 f);
extern s32 abs(s32 value);
extern u32 _u32_div_f(u32 numerator, u32 denominator);

extern s32 Ability_UsesNegatedTargetValueForAiSelfEvaluation(u32 id);
extern void BattleResult_SumSelfValueChanges(void *effectResults, u32 resultCount, s16 *primaryValueChangeOut, s16 *secondaryValueChangeOut);
extern s32 Ability_UsesDiamondTargetingExceptAdjacentCase(u32 id);
extern s32 Battle_TestAiAbilityTargetPositions(AiCandidateBuildContextPrefixView *aiContext, u32 targetUnit, u32 targetTileX, u32 targetTileY, u32 abilityId);
extern u32 Battle_GetAiAbilityEvaluationFlags(AiCandidateBuildContextPrefixView *aiContext);
extern s32 Ability_AllowsAiReferenceAbilityComparison(u32 id);
extern s16 List_Count(AiCandidateBuildRecordView *head);
extern s32 BattleResult_AreOutcomeFlagsAllowedForAiTarget(u32 outcomeFlags);
extern void Unit_SetAiRecordedOutcomeAdjustmentSuppressed(u32 unit, u32 bitValue);

static inline BOOL fl(u32 unit, u32 propertyId, u32 flagMask) { return (Unit_GetProperty(unit, propertyId) & flagMask) != 0; }
s16 Battle_BuildAiActionCandidatesForUnits(AiCandidateBuildContextPrefixView *aiContext, u32 targetFilterMask, u32 invertComparisonResult, u32 randomizeComparisonResult, u32 comparisonReferenceUnit)
{
    s32 maximumListedAbilityCost;
    AiCandidateBuildAbilityHeadView *abilityList;
    s32 hasDispelOperationOutcome;
    u16 abilityId;
    u32 actingUnit;
    u8 sourceTileX;
    long scanIndex;
    s16 primaryEstimateBeforeWeighting;
    s32 secondaryEstimateBeforeWeighting;
    s32 fx;
    s32 clampedPrimaryResourceTotal;
    s32 clampedSecondaryResourceTotal;
    s32 sb;
    AiCandidateBuildRecordView *actionCandidate;
    AiCandidateBuildAbilityNodePrefixView *abilityNode;
    u8 effectResults[0xb0];
    AiCandidateBuildListPrefixView *actionList;
    AiCandidateBuildEffectInputView effectInput;
    u32 effectResultCount;
    u32 targetUnit;
    u32 unitComparisonResult;
    u32 targetIncluded;
    s32 t1;
    u32 battleContext;
    u32 targetTileX;
    u8 sourceTileY;
    u32 targetTileY;

    actionList = Battle_GetCurrentAiActionList(aiContext);
    abilityList = Battle_GetCurrentAiAbilityList(aiContext);
    maximumListedAbilityCost = Unit_GetMaximumListedAbilityCost(aiContext->actingUnit, abilityList);
    goto c0;
b0:
    { AiCandidateBuildRecordView *headToRemove = ((volatile AiCandidateBuildListPrefixView *)actionList)->head; actionList->head = List_Remove(headToRemove, headToRemove); }
c0:
    if (actionList->head != 0) goto b0;
    if (Unit_TestFlag(aiContext->actingUnit, 0x1d) == 0 && Unit_TestFlag(aiContext->actingUnit, 0xa) == 0) fx = 1; else fx = 0;
    if (fx != 0) {
        fx = Unit_HasRecordedAiOutcomeAdjustmentRequest(aiContext->actingUnit);
        if (Unit_IsAiRecordedOutcomeAdjustmentSuppressed(aiContext->actingUnit) != 0) fx = 0;
    }
    scanIndex = 0;
    goto ck;
bk:
    if (Battle_GetUnitTable()[scanIndex] == 0) goto nk;
    if (fl(Battle_GetUnitTable()[scanIndex], 8, 0x20)) goto nk;
    targetUnit = Battle_GetUnitTable()[scanIndex];
    targetIncluded = 0;
    unitComparisonResult = Unit_HaveDifferentUnitFlagsBit0(*(volatile u32 *)&comparisonReferenceUnit, targetUnit);
    if (invertComparisonResult != 0) unitComparisonResult ^= 1;
    if (randomizeComparisonResult != 0) {
        if (Rand_NextU32(0) % 100 > 0x32) unitComparisonResult = 1; else unitComparisonResult = 0;
    }
    if ((targetFilterMask & 2) && unitComparisonResult != 0) targetIncluded = 1;
    if (targetFilterMask & 1) { if (unitComparisonResult == 0) targetIncluded = 1; }
    if (targetFilterMask & 0x10) { if (fl(targetUnit, 8, 4)) targetIncluded = 0; }
    if (targetFilterMask & 0x20) { u32 relationPartnerUnit = Unit_GetSecondBattleRelationPartner(aiContext->actingUnit); if (relationPartnerUnit != targetUnit) targetIncluded = 0; }
    if (targetIncluded == 0) goto nk;
    abilityNode = abilityList->head;
    goto cnd;
bnd:
    actionCandidate = Battle_FindAiAbilityUnitRecordInList(actionList, abilityNode->abilityId, targetUnit);
    if (actionCandidate != 0) {
        if (actionCandidate->candidateFlags & 8) goto nnd;
        if (List_ContainsNode(actionList->head, actionCandidate) != 0) goto nnd;
        if (actionCandidate->evaluatedOutcomeFlags == 0) goto nnd;
        actionList->head = List_Prepend(actionList->head, actionCandidate);
        goto nnd;
    }
    actionCandidate = &actionList->candidateRecords[actionList->candidateRecordCount];
    MI_CpuFill8(actionCandidate, 0, 0x48);
    MI_CpuFill8(&effectInput, 0, 0x1c);
    targetTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    targetTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    sourceTileY = aiContext->sourceTileY;
    sourceTileX = aiContext->sourceTileX;
    actingUnit = aiContext->actingUnit;
    abilityId = abilityNode->abilityId;
    battleContext = Battle_GetContext();
    MI_CpuFill8(&effectInput, 0, 0x1c);
    effectInput.battleContext = battleContext;
    effectInput.sourceUnit = actingUnit;
    effectInput.targetUnit = targetUnit;
    effectInput.abilityId = abilityId;
    effectInput.reactionCheckAbilityId = abilityId;
    effectInput.sourceTileX = sourceTileX;
    effectInput.sourceTileY = sourceTileY;
    effectInput.targetTileX = targetTileX;
    effectInput.targetTileY = targetTileY;
    effectInput.effectValueScaleFx12 = 0x1000;
    effectInput.previewMode = 1;
    effectInput.b = 0;
    effectInput.selfEffectPass = 0;
    effectInput.d = 0;
    effectInput.e = 0;
    effectInput.preserveComputedHitGate = 1;
    effectResultCount = Battle_CalculateAbilityEffectResults(effectResults, &effectInput);
    actionCandidate->targetUnit = targetUnit;
    actionCandidate->abilityId = abilityNode->abilityId;
    actionCandidate->candidateFlags = (unitComparisonResult != 0) ? 1 : 0;
    if (effectResultCount == 0) {
        actionCandidate->candidateFlags |= 0x208;
        actionCandidate->evaluatedOutcomeFlags = 0;
        goto inc;
    }
    actionCandidate->baselineOutcomeFlags = BattleResult_CalculateOutcomeFlags(effectResults, effectResultCount, 1);
    hasDispelOperationOutcome = BattleResult_HasDispelOperationOutcome(effectResults, effectResultCount);
    if (fx == 0) {
        actionCandidate->evaluatedOutcomeFlags = actionCandidate->baselineOutcomeFlags;
    } else {
        actionCandidate->evaluatedOutcomeFlags = BattleResult_CalculateOutcomeFlags(effectResults, effectResultCount, (Unit_HasRecordedZeroHitChance(targetUnit) != 0 && unitComparisonResult != 0) ? 0 : 1);
    }
    actionCandidate->averageHitChance = BattleResult_CalculateAverageHitChance(effectResults, effectResultCount);
    if (actionCandidate->averageHitChance == 0) {
        if (Unit_HasRecordedZeroHitChance(targetUnit) != 0) actionCandidate->candidateFlags |= 0x100;
    }
    if (fx != 0 || unitComparisonResult == 0) {
        Battle_ExcludeAiReflectedAbilityTarget(aiContext, actionCandidate, unitComparisonResult);
        Battle_ApplyAiReactionAbilityFlags(aiContext, actionCandidate, unitComparisonResult, effectResults, effectResultCount);
    }
    if (Ability_IsKindTen(actionCandidate->abilityId) == 0 && actionCandidate->evaluatedOutcomeFlags == 0) actionCandidate->candidateFlags |= 0x100;
    if (actionCandidate->evaluatedOutcomeFlags == 0 && Ability_IsKindTen(actionCandidate->abilityId) == 0) goto inc;
    Battle_AccumulateAiEvaluationMasks(actionCandidate, effectResults, effectResultCount);
    BattleResult_SumTargetValueChanges(effectResults, effectResultCount, &actionCandidate->targetPrimaryValueEstimate, &actionCandidate->targetSecondaryValueEstimate);
    Battle_ReclassifyAiFilterModeOneCandidateOutcome(aiContext, actionCandidate, unitComparisonResult, fx);
    primaryEstimateBeforeWeighting = actionCandidate->targetPrimaryValueEstimate;
    if (primaryEstimateBeforeWeighting < 0) {
        sb = Unit_GetProperty(targetUnit, 0x1d);
        clampedPrimaryResourceTotal = sb + abs(primaryEstimateBeforeWeighting);
        if (clampedPrimaryResourceTotal < 0) {
            clampedPrimaryResourceTotal = 0;
        } else if ((u32)clampedPrimaryResourceTotal > Unit_GetProperty(targetUnit, 0x1e)) {
            clampedPrimaryResourceTotal = Unit_GetProperty(targetUnit, 0x1e);
        }
        actionCandidate->targetPrimaryValueEstimate = -(clampedPrimaryResourceTotal - (s32)Unit_GetProperty(targetUnit, 0x1d));
        if (actionCandidate->targetPrimaryValueEstimate < 0) {
            actionCandidate->targetPrimaryValueEstimate >>= 1;
            if (actionCandidate->targetPrimaryValueEstimate == 0) actionCandidate->targetPrimaryValueEstimate = -1;
        }
        t1 = _u32_div_f(100 * Unit_GetProperty(targetUnit, 0x1d), Unit_GetProperty(targetUnit, 0x1e));
        if (t1 > 0x37 && !(actionCandidate->evaluatedOutcomeFlags & 0x80)) actionCandidate->candidateFlags |= 0x100;
    } else {
        sb = abs(primaryEstimateBeforeWeighting);
        t1 = Unit_GetProperty(targetUnit, 0x1d) - (sb + sb / 2);
        if (t1 <= 0) actionCandidate->candidateFlags |= 0x80;
    }
    secondaryEstimateBeforeWeighting = actionCandidate->targetSecondaryValueEstimate;
    if (secondaryEstimateBeforeWeighting < 0) {
        if (actionCandidate->targetUnit == aiContext->actingUnit) {
            if (t1 < 0) t1 = 0;
            else if (t1 > maximumListedAbilityCost) t1 = maximumListedAbilityCost;
            actionCandidate->targetSecondaryValueEstimate = -(t1 - maximumListedAbilityCost);
        } else {
            sb = Unit_GetProperty(targetUnit, 0x1f);
            clampedSecondaryResourceTotal = sb + abs(secondaryEstimateBeforeWeighting);
            if (clampedSecondaryResourceTotal < 0) {
                clampedSecondaryResourceTotal = 0;
            } else if ((u32)clampedSecondaryResourceTotal > Unit_GetProperty(targetUnit, 0x20)) {
                clampedSecondaryResourceTotal = Unit_GetProperty(targetUnit, 0x20);
            }
            actionCandidate->targetSecondaryValueEstimate = -(clampedSecondaryResourceTotal - maximumListedAbilityCost);
        }
        if (actionCandidate->targetSecondaryValueEstimate < 0) {
            actionCandidate->targetSecondaryValueEstimate >>= 1;
            if (actionCandidate->targetSecondaryValueEstimate == 0) actionCandidate->targetSecondaryValueEstimate = -1;
        }
    }
    if (actionCandidate->targetSecondaryValueEstimate > 0) {
        if (Unit_GetProperty(targetUnit, 0x1f) == 0) actionCandidate->targetSecondaryValueEstimate = 0;
    }
    if (actionCandidate->targetPrimaryValueEstimate == 0 && actionCandidate->targetSecondaryValueEstimate == 0) {
        if (!(actionCandidate->evaluatedOutcomeFlags & 0xd0)) {
            if (actionCandidate->evaluatedOutcomeFlags & 0x300) { actionCandidate->evaluatedOutcomeFlags &= ~7; actionCandidate->evaluatedOutcomeFlags &= ~0x300; }
        }
    }
    if (actionCandidate->averageHitChance == 0) {
        if (hasDispelOperationOutcome != 0 || unitComparisonResult == 0) actionCandidate->candidateFlags |= 0x100;
    }
    if (Ability_UsesNegatedTargetValueForAiSelfEvaluation(actionCandidate->abilityId) == 0) {
        BattleResult_SumSelfValueChanges(effectResults, effectResultCount, &actionCandidate->selfPrimaryValueEstimate, &actionCandidate->selfSecondaryValueEstimate);
    } else {
        actionCandidate->selfPrimaryValueEstimate = -actionCandidate->targetPrimaryValueEstimate;
    }
    if (actionCandidate->selfPrimaryValueEstimate > 0) {
        if ((s32)Unit_GetProperty(targetUnit, 0x1d) <= actionCandidate->selfPrimaryValueEstimate) actionCandidate->candidateFlags |= 8;
    }
    if (aiContext->actingUnit != targetUnit && Ability_UsesDiamondTargetingExceptAdjacentCase(actionCandidate->abilityId) != 0) {
        u32 checkedTargetTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
        u32 checkedTargetTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
        if (Battle_TestAiAbilityTargetPositions(aiContext, targetUnit, (u8)checkedTargetTileX, (u8)checkedTargetTileY, actionCandidate->abilityId) == 0) actionCandidate->candidateFlags |= 0x40;
    }
    actionList->head = List_Prepend(actionList->head, actionCandidate);
inc:
    actionList->candidateRecordCount++;
nnd:
    abilityNode = abilityNode->next;
cnd:
    if (abilityNode != 0) goto bnd;
nk:
    scanIndex++;
ck:
    if (scanIndex < 0x12) goto bk;
    if (Battle_GetAiAbilityEvaluationFlags(aiContext) & 0x40) {
        AiCandidateBuildRecordView *flagUpdateCandidate;
        flagUpdateCandidate = actionList->head;
        goto cx;
    bx:
        if (flagUpdateCandidate->candidateFlags & 4) goto nx;
        if (Ability_AllowsAiReferenceAbilityComparison(flagUpdateCandidate->abilityId) == 0) goto nx;
        {
            AiCandidateBuildRecordView *comparisonAbilityCandidate;
            s32 candidateIndex;
            comparisonAbilityCandidate = 0;
            candidateIndex = 0;
            goto ci;
        bi:
            {
                AiCandidateBuildRecordView *scannedCandidate = &actionList->candidateRecords[candidateIndex];
                candidateIndex++;
                if (scannedCandidate->abilityId == 0x31f && scannedCandidate->targetUnit == flagUpdateCandidate->targetUnit) comparisonAbilityCandidate = scannedCandidate;
            }
        ci:
            if (candidateIndex < actionList->candidateRecordCount) goto bi;
            if (comparisonAbilityCandidate != 0) {
                switch (flagUpdateCandidate->evaluatedOutcomeFlags & 7) {
                case 1:
                    if ((comparisonAbilityCandidate->evaluatedOutcomeFlags & 7) != 1) goto nx;
                    break;
                case 2:
                    if ((comparisonAbilityCandidate->evaluatedOutcomeFlags & 7) != 2) goto nx;
                    break;
                default:
                    goto nx;
                }
            }
        }
        flagUpdateCandidate->candidateFlags |= 4;
    nx:
        flagUpdateCandidate = flagUpdateCandidate->next;
    cx:
        if (flagUpdateCandidate != 0) goto bx;
    }
    actionList->linkedCandidateCount = List_Count(actionList->head);
    if ((*(u32 *)((u8 *)aiContext + 0x11008) & 1) && !(aiContext->fa & 0x10) && Unit_HasRecordedAiOutcomeAdjustmentRequest(aiContext->actingUnit) != 0) {
        Unit_SetAiRecordedOutcomeAdjustmentSuppressed(aiContext->actingUnit, 1);
        if (actionList->candidateRecordCount != 0) {
            scanIndex = 0;
            goto cy;
        by:
            {
                actionCandidate = &actionList->candidateRecords[scanIndex];
                if (!(actionCandidate->candidateFlags & 8) && (actionCandidate->candidateFlags & 1)) {
                    if (BattleResult_AreOutcomeFlagsAllowedForAiTarget(actionCandidate->baselineOutcomeFlags) == 0 && actionCandidate->baselineOutcomeFlags == actionCandidate->evaluatedOutcomeFlags) {
                        Unit_SetAiRecordedOutcomeAdjustmentSuppressed(aiContext->actingUnit, 0);
                        goto out;
                    }
                }
            }
            scanIndex++;
        cy:
            if (scanIndex < actionList->candidateRecordCount) goto by;
        }
    }
out:
    return actionList->linkedCandidateCount;
}
