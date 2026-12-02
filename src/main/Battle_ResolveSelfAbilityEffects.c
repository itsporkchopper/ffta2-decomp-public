#include "battle_action.h"

typedef struct { u8 pad[0x10]; u32 unit; u16 stateChangeKind; u16 sameUnitSelfEffectRequested : 1; u16 equipmentRecoveryUseRecorded : 1; u16 q2 : 1; } SelfEffectStateChangeRecordPrefix;

typedef struct {
    u32 battleContext;
    u32 sourceUnit;
    u32 targetUnit;
    u16 abilityId;
    u16 reactionCheckAbilityId;
    u8 sourceTileX, sourceTileY, targetTileX, targetTileY;
    u32 effectValueScaleFx12;
    u32 previewMode : 1;
    u32 f1 : 1;
    u32 selfEffectPass : 1;
    u32 retryEligibilityWithClearedUnitFlags : 1;
    u32 initialEligibilityAndHitChanceOverride : 1;
} SelfAbilityEffectCalculationInput;

extern s32 Unit_TestKoStatus(u32 unit);
extern s32 Unit_TestFlagSafe(u32 unit, s32 flagIndex);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 Battle_CalculateAbilityEffectResults(void *effectResultBuffer, void *calculationInputs);
extern s32 BattleResult_HasSelfEffectRecords(void *effectResults, s32 effectResultCount);
extern BattleUnitResult *Battle_AppendUnitResultNode(BattleActionResult *actionResultNode, s32 appendToSelfEffectList, s32 appendToReactionList);
extern s32 BattleResult_ShouldUseSelfEffectAnimationNineteen(void *effectResults, s32 effectResultCount);
extern void BattleResult_BuildUnitPresentation(u32 battleContext, void *presentationOut, void *effectResults, s32 effectResultCount, ...);
extern void Battle_AppendResultNotifications(BattleActionList *resultListOwner, void *effectResults, s32 effectResultCount, u32 z, u32 arg);
extern s32 BattleResult_HasFadeOutRequest(void *effectResults, s32 effectResultCount);
extern SelfEffectStateChangeRecordPrefix *Battle_ReserveStateChangeOrTileInteractionRecord(u32 stateChangeAndFollowupContext);
extern u32 BattleResult_HasUnitSelfEffectFollowupRequest(void *effectResults, s32 effectResultCount);
extern u32 BattleResult_HasEquipmentRecoveryUse(void *effectResults, s32 effectResultCount);

#pragma opt_lifetimes off
SelfEffectStateChangeRecordPrefix *Battle_ResolveSelfAbilityEffects(void *effectResultBuffer, BattleActionList *resultListOwner, u32 battleContextInput, BattleActionDescriptor *actionDescriptor, BattleActionResult *actionResultNodeInput, u8 sourceTileX, u8 sourceTileY, u8 targetTileX, u8 targetTileY, u32 previewMode, u32 retryEligibilityWithClearedUnitFlags, u32 stateChangeAndFollowupContext)
{
    SelfAbilityEffectCalculationInput calculationInputs;
    u32 battleContext = battleContextInput;
    void *effectResults = effectResultBuffer;
    BattleActionResult *actionResultNode = actionResultNodeInput;
    s32 actingUnitWasKo;
    SelfEffectStateChangeRecordPrefix *stateChangeRecord = 0;
    u16 abilityId;
    s32 fadeOutRequested;
    u32 initialEligibilityAndHitChanceOverride;
    u32 ent;
    BattleUnitResult *unitResultNode;
    s32 effectResultCount;
    s32 s2;
    actingUnitWasKo = Unit_TestKoStatus(actionResultNode->actingUnit);
    s2 = Unit_TestFlagSafe(actionResultNode->actingUnit, 2);
    initialEligibilityAndHitChanceOverride = actionDescriptor->eligibilityOverride;
    ent = actionResultNode->actingUnit;
    abilityId = actionResultNode->descriptor.abilityId;
    MI_CpuFill8(&calculationInputs, 0, 0x1c);
    calculationInputs.sourceTileX = sourceTileX;
    calculationInputs.sourceTileY = sourceTileY;
    calculationInputs.targetTileX = targetTileX;
    calculationInputs.targetTileY = targetTileY;
    calculationInputs.effectValueScaleFx12 = 0x1000;
    calculationInputs.previewMode = previewMode;
    calculationInputs.f1 = 0;
    calculationInputs.selfEffectPass = 1;
    calculationInputs.retryEligibilityWithClearedUnitFlags = retryEligibilityWithClearedUnitFlags;
    calculationInputs.battleContext = battleContext;
    calculationInputs.initialEligibilityAndHitChanceOverride = initialEligibilityAndHitChanceOverride;
    calculationInputs.sourceUnit = ent;
    calculationInputs.abilityId = abilityId;
    calculationInputs.targetUnit = ent;
    calculationInputs.reactionCheckAbilityId = abilityId;
    effectResultCount = Battle_CalculateAbilityEffectResults(effectResults, &calculationInputs);
    if (actingUnitWasKo == 0 && Unit_TestKoStatus(actionResultNode->actingUnit) != 0) ent = 1; else ent = 0;
    if (s2 == 0 && Unit_TestFlagSafe(actionResultNode->actingUnit, 2) != 0) s2 = 1; else s2 = 0;
    if (BattleResult_HasSelfEffectRecords(effectResults, effectResultCount) != 0) {
        unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 1, 0);
        unitResultNode->unit = actionResultNode->actingUnit;
        unitResultNode->stateAnimationId = 0xfffe;
        unitResultNode->facingDirection = actionResultNode->facingDirection;
        BattleResult_BuildUnitPresentation(battleContext, unitResultNode->steps, effectResults, effectResultCount,
                      BattleResult_ShouldUseSelfEffectAnimationNineteen(effectResults, effectResultCount) ? 0x13 : 0xfffe, 0xfffe, 1, 0, 0, unitResultNode->unit, 0, 0, 0, stateChangeAndFollowupContext, 1);
        Battle_AppendResultNotifications(resultListOwner, effectResults, effectResultCount, actionResultNode->actingUnit, actionResultNode->actingUnit);
        actionResultNode->actionResultFlags |= 8;
        unitResultNode->presentationCount = 1;
        fadeOutRequested = BattleResult_HasFadeOutRequest(effectResults, effectResultCount);
        if (ent != 0 || s2 != 0 || fadeOutRequested != 0) {
            stateChangeRecord = Battle_ReserveStateChangeOrTileInteractionRecord(stateChangeAndFollowupContext);
            stateChangeRecord->unit = actionResultNode->actingUnit;
            if (fadeOutRequested != 0) stateChangeRecord->stateChangeKind = 2;
            else if (s2 != 0) stateChangeRecord->stateChangeKind = 1;
            else stateChangeRecord->stateChangeKind = 0;
            stateChangeRecord->sameUnitSelfEffectRequested = (u16)BattleResult_HasUnitSelfEffectFollowupRequest(effectResults, effectResultCount);
            stateChangeRecord->equipmentRecoveryUseRecorded = (u16)BattleResult_HasEquipmentRecoveryUse(effectResults, effectResultCount);
            stateChangeRecord->q2 = 1;
        }
    }
    return stateChangeRecord;
}
