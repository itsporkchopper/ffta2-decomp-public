#include "types.h"

typedef struct { u8 pad[0x1c]; u32 abilityId; u8 pad2[0xc]; u16 actionResultFlags; u8 pad4[6]; u8 facingDirection; u8 p35; u16 f36; u32 actingUnit; } SelfEffectActionResultPrefix;
typedef struct { u8 pad[0x1c]; } Dummy;
typedef struct { u8 pad[0x10]; u32 unit; u16 stateChangeKind; u16 q0 : 1; u16 q1 : 1; u16 q2 : 1; } SelfEffectStateChangeRecordPrefix;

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
    u32 f3 : 1;
    u32 f4 : 1;
} SelfAbilityEffectCalculationInput;

typedef struct { u16 h0; u16 lo : 8; u16 bt : 1; } P3;

typedef struct {
    u8 pad0[0x10];
    u32 unit;
    u8 pad14[4];
    u16 stateAnimationId;
    u8 presentationCount : 4;
    u8 b1a_hi : 4;
    u8 facingDirection : 4;
    u8 b1b_hi : 4;
} SelfEffectUnitResultPrefix;

extern s32 Unit_TestStateFlagOne(u32 e);
extern s32 Unit_TestFlagSafe(u32 e, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Battle_CalculateAbilityEffectResults(void *effectResultBuffer, void *calculationInputs);
extern s32 BattleResult_HasSelfEffectRecords(void *self, s32 bit);
extern SelfEffectUnitResultPrefix *Battle_AppendUnitResultNode(void *x, s32 a, s32 b);
extern s32 BattleResult_ShouldUseSelfEffectAnimationNineteen(void *self, s32 bit);
extern void BattleResult_BuildUnitPresentation(u32 battleContext, void *presentationOut, void *effectResults, s32 effectResultCount, ...);
extern void Battle_AppendResultNotifications(u32 a, void *self, s32 bit, u32 e, u32 e2);
extern s32 BattleResult_HasFadeOutRequest(void *self, s32 bit);
extern SelfEffectStateChangeRecordPrefix *Battle_ReserveStateChangeOrTileInteractionRecord(u32 a);
extern u32 BattleResult_HasUnitSelfEffectFollowupRequest(void *self, s32 bit);
extern u32 BattleResult_HasEquipmentRecoveryUse(void *self, s32 bit);

#pragma opt_lifetimes off
SelfEffectStateChangeRecordPrefix *Battle_ResolveSelfAbilityEffects(void *effectResultBuffer, u32 resultListOwner, u32 battleContextInput, P3 *actionDescriptor, SelfEffectActionResultPrefix *actionResultNodeInput, u8 sourceTileX, u8 sourceTileY, u8 targetTileX, u8 targetTileY, u32 previewMode, u32 a10, u32 stateChangeAndFollowupContext)
{
    SelfAbilityEffectCalculationInput calculationInputs;
    u32 battleContext = battleContextInput;
    void *effectResults = effectResultBuffer;
    SelfEffectActionResultPrefix *actionResultNode = actionResultNodeInput;
    s32 r8;
    SelfEffectStateChangeRecordPrefix *stateChangeRecord = 0;
    u16 abilityId;
    s32 fadeOutRequested;
    u32 rv1;
    u32 ent;
    SelfEffectUnitResultPrefix * unitResultNode;
    s32 effectResultCount;
    s32 s2;
    r8 = Unit_TestStateFlagOne(actionResultNode->actingUnit);
    s2 = Unit_TestFlagSafe(actionResultNode->actingUnit, 2);
    rv1 = actionDescriptor->bt;
    ent = actionResultNode->actingUnit;
    abilityId = actionResultNode->abilityId;
    MI_CpuFill8(&calculationInputs, 0, 0x1c);
    calculationInputs.sourceTileX = sourceTileX;
    calculationInputs.sourceTileY = sourceTileY;
    calculationInputs.targetTileX = targetTileX;
    calculationInputs.targetTileY = targetTileY;
    calculationInputs.effectValueScaleFx12 = 0x1000;
    calculationInputs.previewMode = previewMode;
    calculationInputs.f1 = 0;
    calculationInputs.selfEffectPass = 1;
    calculationInputs.f3 = a10;
    calculationInputs.battleContext = battleContext;
    calculationInputs.f4 = rv1;
    calculationInputs.sourceUnit = ent;
    calculationInputs.abilityId = abilityId;
    calculationInputs.targetUnit = ent;
    calculationInputs.reactionCheckAbilityId = abilityId;
    effectResultCount = Battle_CalculateAbilityEffectResults(effectResults, &calculationInputs);
    if (r8 == 0 && Unit_TestStateFlagOne(actionResultNode->actingUnit) != 0) ent = 1; else ent = 0;
    if (s2 == 0 && Unit_TestFlagSafe(actionResultNode->actingUnit, 2) != 0) s2 = 1; else s2 = 0;
    if (BattleResult_HasSelfEffectRecords(effectResults, effectResultCount) != 0) {
        unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 1, 0);
        unitResultNode->unit = actionResultNode->actingUnit;
        unitResultNode->stateAnimationId = 0xfffe;
        unitResultNode->facingDirection = actionResultNode->facingDirection;
        BattleResult_BuildUnitPresentation(battleContext, (u8 *)unitResultNode + 0x60, effectResults, effectResultCount,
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
            stateChangeRecord->q0 = (u16)BattleResult_HasUnitSelfEffectFollowupRequest(effectResults, effectResultCount);
            stateChangeRecord->q1 = (u16)BattleResult_HasEquipmentRecoveryUse(effectResults, effectResultCount);
            stateChangeRecord->q2 = 1;
        }
    }
    return stateChangeRecord;
}
