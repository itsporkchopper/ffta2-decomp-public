#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_common_subs off

extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern s32 Ability_HasEffectOperation0F(u32 abilityId);
extern s32 Battle_HasWeaponAttackAreaExpansion(u32 sourceUnit, u32 abilityId, u32 weaponItemId);
extern u32 EventScript_ResolvePlacementTemplateIndex(u32 templateSelector);
extern u32 AbilityData_GetRecord(u32 abilityId);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(u32 sourceUnit, u32 targetUnit, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY, u32 checkedAbilityId, void *reactionAbilityIdOut);
extern s32 Unit_TestFlagSafe(u32 unit, u32 flagIndex);
extern s32 Unit_TestFlag(u32 unit, s32 flagIndex);
extern void Unit_SetFlag(u32 unit, u32 flagIndex, u32 bitValue);
extern s32 Ability_HasBeyondUnitRelocationOperation(u32 abilityId);
extern u32 BattleCalc_CallFunction(void *calculationContext, s32 programClassIndex, s32 functionIndex, const void *argumentFormat, ...);
extern void Unit_RecordZeroHitChance(u32 unit);
extern void Unit_RecordAiOutcomeAdjustmentRequest(u32 unit);
extern s32 UnitActor_TestPercentChance(u32 unit, s32 probability);
extern void Unit_RecordReactionAbilityActivation(u32 unit);
extern void Unit_SelfCopyTwelveByteBuffer(void *selfCopyBuffer, u32 unit);
extern void BitArray_Set(void *bitArray, s32 bitIndex, s32 bitValue);
extern u32 Unit_IsFlagFiveSet(u32 unit);
extern s32 Unit_CanTriggerEquipmentRecovery(u32 unit);
extern void Unit_RecordEquipmentRecoveryUse(u32 unit);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern s32 BattleScript_CallEntryFunctionWithArguments(void *entryScriptContext, u32 sourceUnit, u32 targetUnit, u32 abilityId, u32 effectValue, u32 outcomeFlags, u32 reactionAbilityId, u32 operationFunctionIndex);
extern s32 Unit_HaveDifferentUnitFlagsBit0(u32 sourceUnit, u32 targetUnit);
extern u32 BattleResult_GetOutcomeFlags(void *effectResults, s32 effectResultCount);
extern void Unit_RecordAiFilterModeOneReclassificationBlock(u32 unit);
extern s32 BattleScript_CallUnitOutcomeHook(void *entryScriptContext, u32 unit);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);

extern const char gBattleEffectEligibilityArgumentFormat[];
extern const char gBattleEffectRetryEligibilityArgumentFormat[];
extern const char gBattleEffectHitChanceArgumentFormat[];
extern const char gBattleEffectValueArgumentFormat[];
extern const char gBattleEffectPreviewOperationArgumentFormat[];
extern const char gBattleEffectUnsuccessfulOperationArgumentFormat[];
extern const char gBattleEffectPrimaryOperationArgumentFormat[];
extern const char gBattleEffectRemainderOperationArgumentFormat[];
extern const char gBattleEffectUnitPairHookArgumentFormat[];
extern const char gBattleEffectCompletionHookArgumentFormat[];

typedef struct {
    u32 previewMode : 1; u32 f1 : 1; u32 selfEffectPass : 1; u32 retryEligibilityWithClearedUnitFlags : 1; u32 initialEligibilityAndHitChanceOverride : 1;
    u32 entryFunctionHookSuppressed : 1; u32 allowFailedEligibility : 1; u32 f7 : 1; u32 f8 : 1; u32 preserveComputedHitGate : 1;
} AbilityEffectCalculationControlBitsView;
typedef struct {
    u8 *g;
    u32 sourceUnit;
    u32 targetUnit;
    u16 abilityId;
    u16 reactionCheckAbilityId;
    u8 sourceTileX;
    u8 sourceTileY;
    s8 targetTileX;
    s8 targetTileY;
    s32 effectValueScaleFx12;
    AbilityEffectCalculationControlBitsView controlBits;
} BattleAbilityEffectCalculationInput;
typedef struct {
    u32 outcomeFlags, hitChancePercent, effectValue, operationFunctionIndex;
    u32 unitFlagChangeBitsets[6];
    u32 effectIndexAndFlags;
} AbilityEffectResultRecordView;
typedef struct { u8 pad[0x20]; union { u32 f20; struct { u32 lo : 24; u32 b24 : 1; } s; } u; } V40;
typedef struct { u32 a, b, c; } Bf;

static inline s32 chk(u32 unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

#define G32(off) (*(u32 *)(b->g + (off)))

s32 Battle_CalculateAbilityEffectResults(u8 *effectResultBuffer, BattleAbilityEffectCalculationInput *b)
{
    u32 operationFunctionIndex;
    u32 previewMode;
    u32 effectTargetUnit;
    u32 resultByteOffset;
    AbilityEffectResultRecordView *effectResult;
    u32 eligibilityFunctionIndex;
    u8 *effectValueBase;
    Bf buf;
    u16 reactionAbilityId;
    u32 remainderResultByteOffset;
    s32 minimumEffectValue;
    u8 *hitChanceBase;
    s32 effectResultCount;
    s32 abilityEffectIndex;
    u32 hitChanceFunctionIndex;
    u32 effectValueFunctionIndex;
    s32 eligibilityResult;
    u32 unitOutcomeHookPending;
    u32 eligibilityRetryPassed;
    u32 v6c;
    u32 v68;
    u32 secondaryResourceSplitEnabled;
    u32 reactionCheckResult;
    u32 reactionRequiresSuccessfulHit;
    u32 v58;
    u32 savedSourceTileX;
    u32 savedSourceTileY;
    u32 savedTargetTileX;
    u32 savedTargetTileY;
    u32 v44;
    u32 abilityRecordAddress;
    u32 previewOutcomeFlags;
    u32 sourcePrimaryWeaponId;
    u32 v34;
    u32 v30;
    u32 passesHitGate;
    u8 *battleContextForEntryHook;
    u32 v2c;
    u32 secondaryResourceOverflowValue;
    u32 *hitChanceSlot;
    u32 operationValue;
    AbilityEffectResultRecordView *effectResultForFlagCopy;
    u32 eligibilityAndHitChanceOverrideActive;
    s32 hitChancePercent;
    u32 valueChangeChannelFlags;
    u32 reactionAbilitySelector;
    u32 primaryValueChannelFlag;

    previewMode = b->controlBits.previewMode;
    if (b->sourceUnit != 0) {
        savedSourceTileX = (u8)Unit_GetBattleSlotProperty(b->sourceUnit, 0x2e);
        savedSourceTileY = (u8)Unit_GetBattleSlotProperty(b->sourceUnit, 0x2f);
    }
    if (b->targetUnit != 0) {
        savedTargetTileX = (u8)Unit_GetBattleSlotProperty(b->targetUnit, 0x2e);
        savedTargetTileY = (u8)Unit_GetBattleSlotProperty(b->targetUnit, 0x2f);
    }
    sourcePrimaryWeaponId = Unit_GetNthWeapon(b->sourceUnit, 0);
    reactionAbilityId = effectResultCount = 0;
    if (b->controlBits.selfEffectPass == 0) {
        *(u16 *)(b->g + 0xc400 + 0xae) = effectResultCount;
        *(u32 *)(b->g + 0xc000 + 0x4a8) = (u32)effectResultBuffer;
        *(u16 *)(b->g + 0xc400 + 0xac) = effectResultCount;
    }
    if (chk(b->targetUnit)) return 0;
    if (Ability_HasEffectOperation0F(b->abilityId) != 0) {
        if (EventScript_ResolvePlacementTemplateIndex(0x7f) == 0xff) return 0;
    }
    abilityRecordAddress = AbilityData_GetRecord(b->abilityId);
    unitOutcomeHookPending = 0;
    if (b->controlBits.selfEffectPass != 0) {
        reactionCheckResult = unitOutcomeHookPending;
    } else {
        effectTargetUnit = b->targetUnit;
        reactionCheckResult = Battle_CheckReactionAbilityFromUnitFlags(b->sourceUnit, effectTargetUnit, b->sourceTileX, b->sourceTileY, b->targetTileX, b->targetTileY, b->reactionCheckAbilityId, &reactionAbilityId);
    }
    v6c = 0;
    if (b->targetUnit != 0) v6c = Unit_TestFlagSafe(b->targetUnit, 1);
    if (b->sourceUnit != 0) Unit_TestFlagSafe(b->sourceUnit, 1);
    if (b->controlBits.initialEligibilityAndHitChanceOverride) eligibilityAndHitChanceOverrideActive = 1; else eligibilityAndHitChanceOverrideActive = 0;
    v58 = Unit_TestFlag(effectTargetUnit, 0xe);
    abilityEffectIndex = 0;
    hitChanceBase = effectResultBuffer + 4;
    effectValueBase = effectResultBuffer + 8;
    { s32 effectValueMagnitudeLimit = 999; minimumEffectValue = -effectValueMagnitudeLimit; }
    goto lcond;
lbody:
    v68 = v6c;
    effectTargetUnit = b->targetUnit;
    eligibilityRetryPassed = 0;
    *(u8 *)(b->g + 0xc000 + 0x4b3) = abilityEffectIndex;
    secondaryResourceSplitEnabled = 0;
    reactionRequiresSuccessfulHit = 0;
    switch (abilityEffectIndex) {
    case 0:
        eligibilityFunctionIndex = *(u8 *)(abilityRecordAddress + 0x10);
        operationFunctionIndex = *(u8 *)(abilityRecordAddress + 0x11);
        hitChanceFunctionIndex = *(u8 *)(abilityRecordAddress + 0x12);
        effectValueFunctionIndex = *(u8 *)(abilityRecordAddress + 0x13);
        break;
    case 1:
        eligibilityFunctionIndex = *(u8 *)(abilityRecordAddress + 0x14);
        operationFunctionIndex = *(u8 *)(abilityRecordAddress + 0x15);
        hitChanceFunctionIndex = *(u8 *)(abilityRecordAddress + 0x16);
        effectValueFunctionIndex = *(u8 *)(abilityRecordAddress + 0x17);
        break;
    case 2:
        eligibilityFunctionIndex = *(u8 *)(abilityRecordAddress + 0x18);
        operationFunctionIndex = *(u8 *)(abilityRecordAddress + 0x19);
        hitChanceFunctionIndex = *(u8 *)(abilityRecordAddress + 0x1a);
        effectValueFunctionIndex = *(u8 *)(abilityRecordAddress + 0x1b);
        break;
    case 3:
        eligibilityFunctionIndex = *(u8 *)(abilityRecordAddress + 0x1c);
        operationFunctionIndex = *(u8 *)(abilityRecordAddress + 0x1d);
        hitChanceFunctionIndex = *(u8 *)(abilityRecordAddress + 0x1e);
        effectValueFunctionIndex = *(u8 *)(abilityRecordAddress + 0x1f);
        break;
    }
    if (eligibilityFunctionIndex == 0) goto lexit;
    if (Battle_HasWeaponAttackAreaExpansion(b->sourceUnit, b->abilityId, sourcePrimaryWeaponId) != 0) eligibilityFunctionIndex = 0xf;
    if (G32(0xc930) & 0x40000000) eligibilityFunctionIndex = 0xf;
    if (eligibilityFunctionIndex == 2) {
        if (effectTargetUnit != 0) goto lnext;
    }
    if (eligibilityFunctionIndex == 0xa) {
        if (b->controlBits.selfEffectPass == 0) goto lnext;
        resultByteOffset = effectResultCount * 0x2c;
        effectTargetUnit = b->sourceUnit;
        effectResult = (AbilityEffectResultRecordView *)(effectResultBuffer + resultByteOffset);
        effectResult->effectIndexAndFlags |= 0x10;
        v68 = 0;
    } else {
        if (b->controlBits.selfEffectPass != 0) goto lnext;
        resultByteOffset = effectResultCount * 0x2c;
        effectResult = (AbilityEffectResultRecordView *)(effectResultBuffer + resultByteOffset);
        effectResult->effectIndexAndFlags &= ~0x10;
    }
    if (Ability_HasBeyondUnitRelocationOperation(b->abilityId) != 0) Unit_SetFlag(effectTargetUnit, 0xe, 0);
    eligibilityResult = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 2, eligibilityFunctionIndex, gBattleEffectEligibilityArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId, previewMode);
    if (previewMode != 0) {
        if (Ability_HasBeyondUnitRelocationOperation(b->abilityId) != 0) Unit_SetFlag(effectTargetUnit, 0xe, v58);
    }
    if (eligibilityFunctionIndex == 0x12 || eligibilityFunctionIndex == 0x14 || eligibilityFunctionIndex - 0x16 <= 1) {
        if (eligibilityAndHitChanceOverrideActive != 0) eligibilityResult = 1;
    } else if (b->controlBits.retryEligibilityWithClearedUnitFlags != 0) {
        if (eligibilityResult == 0 && previewMode == 0) {
            v2c = Unit_TestFlagSafe(effectTargetUnit, 1);
            v44 = Unit_TestFlagSafe(effectTargetUnit, 2);
            if (v2c != 0 || v44 != 0) {
                Unit_SetFlag(effectTargetUnit, 1, 0);
                Unit_SetFlag(effectTargetUnit, 2, 0);
                eligibilityResult = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 2, eligibilityFunctionIndex, gBattleEffectRetryEligibilityArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId, 1);
                if (eligibilityResult != 0) eligibilityRetryPassed = 1;
                Unit_SetFlag(effectTargetUnit, 1, v2c);
                Unit_SetFlag(effectTargetUnit, 2, v44);
            }
        }
    }
    if (b->controlBits.allowFailedEligibility == 0 && eligibilityRetryPassed == 0 && eligibilityResult == 0) goto lnext;
    ((AbilityEffectResultRecordView *)(effectResultBuffer + effectResultCount * 0x2c))->operationFunctionIndex = operationFunctionIndex;
    effectResult->outcomeFlags = 0;
    if (hitChanceFunctionIndex == 0) {
        *(u32 *)(hitChanceBase + resultByteOffset) = 0;
        hitChanceSlot = (u32 *)(hitChanceBase + resultByteOffset);
    } else {
        if (eligibilityRetryPassed != 0) {
            v2c = Unit_TestFlagSafe(effectTargetUnit, 1);
            v44 = Unit_TestFlagSafe(effectTargetUnit, 2);
            Unit_SetFlag(effectTargetUnit, 1, 0);
            Unit_SetFlag(effectTargetUnit, 2, 0);
        }
        hitChanceSlot = (u32 *)(hitChanceBase + resultByteOffset);
        *(u32 *)(hitChanceBase + resultByteOffset) = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 1, hitChanceFunctionIndex, gBattleEffectHitChanceArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId, previewMode);
        if (eligibilityRetryPassed != 0) {
            Unit_SetFlag(effectTargetUnit, 1, v2c);
            Unit_SetFlag(effectTargetUnit, 2, v44);
        }
        if (previewMode == 0 && *hitChanceSlot == 0) {
            Unit_RecordZeroHitChance(effectTargetUnit);
            Unit_RecordAiOutcomeAdjustmentRequest(b->sourceUnit);
        }
    }
    if (*hitChanceSlot != 0) {
        if (eligibilityRetryPassed == 0 && eligibilityAndHitChanceOverrideActive == 0) {} else *hitChanceSlot = 0x64;
    }
    *(u32 *)(effectValueBase + resultByteOffset) = 0;
    if (b->controlBits.f7) effectValueFunctionIndex = 2;
    if (effectValueFunctionIndex != 0) {
        *(u32 *)(effectValueBase + resultByteOffset) = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 4, effectValueFunctionIndex, gBattleEffectValueArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId, previewMode);
        if (eligibilityRetryPassed != 0 && (s32)*(u32 *)(effectValueBase + resultByteOffset) < 0) *(u32 *)(effectValueBase + resultByteOffset) = 0;
    }
    operationValue = ((AbilityEffectResultRecordView *)effectValueBase)[effectResultCount].outcomeFlags;
    previewOutcomeFlags = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, operationFunctionIndex, gBattleEffectPreviewOperationArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId, 1, operationValue);
    valueChangeChannelFlags = previewOutcomeFlags & 0xc;
    if (valueChangeChannelFlags != 0) {
        s32 *effectValueToScale = (s32 *)(effectValueBase + effectResultCount * 0x2c);
        s32 effectValueAfterScaling;
        *effectValueToScale = (s32)((s64)((s64)(*effectValueToScale << 12) * b->effectValueScaleFx12 + 0x800) >> 12) >> 12;
        effectValueAfterScaling = *effectValueToScale;
        effectValueAfterScaling = (-999 > effectValueAfterScaling) ? minimumEffectValue : (effectValueAfterScaling > 999) ? 999 : effectValueAfterScaling;
        *(s32 *)(effectValueBase + resultByteOffset) = effectValueAfterScaling;
    }
    if (b->controlBits.f1 != 0 && eligibilityFunctionIndex != 0xa) {
        effectResult->effectIndexAndFlags &= ~0x400;
        if (reactionCheckResult != 0) {
            reactionAbilitySelector = reactionAbilityId;
            switch (reactionAbilitySelector) {
            case 825: case 826: case 828:
                goto l1358;
            case 827: case 830: case 837:
                if (b->controlBits.f8 != 0) goto l14ac;
l1358:
                if (*hitChanceSlot == 0x64) goto l14ac;
                unitOutcomeHookPending = 1;
                *hitChanceSlot = 0;
                if (previewMode == 0) {
                    Unit_RecordReactionAbilityActivation(effectTargetUnit);
                    Unit_RecordAiOutcomeAdjustmentRequest(b->sourceUnit);
                }
                goto l14ac;
            case 834: case 839:
                if (operationFunctionIndex != 0 && valueChangeChannelFlags != 0) {
                    if (!(((previewOutcomeFlags & 1) && (s32)*(u32 *)(effectValueBase + resultByteOffset) > 0) || ((previewOutcomeFlags & 2) && (s32)*(u32 *)(effectValueBase + resultByteOffset) < 0))) goto l14ac;
                    primaryValueChannelFlag = previewOutcomeFlags & 4;
                    if (primaryValueChannelFlag && (previewOutcomeFlags & 8)) goto l14ac;
                    switch (reactionAbilitySelector) {
                    case 834:
                        if (operationFunctionIndex != 1) goto l14ac;
                        if (primaryValueChannelFlag == 0) goto l14ac;
                        if (previewMode == 0) secondaryResourceSplitEnabled = 1;
                        effectResult->effectIndexAndFlags |= 0x400;
                        unitOutcomeHookPending = 1;
                        reactionRequiresSuccessfulHit = 1;
                        goto l14ac;
                    case 839:
                        if (primaryValueChannelFlag == 0) goto l14ac;
                        ((AbilityEffectResultRecordView *)(effectResultBuffer + effectResultCount * 0x2c))->effectIndexAndFlags |= 0x400;
                        *hitChanceSlot = 0;
                        ((AbilityEffectResultRecordView *)(effectResultBuffer + effectResultCount * 0x2c))->effectIndexAndFlags |= 0x800;
                        if (previewMode == 0) {
                            Unit_RecordReactionAbilityActivation(effectTargetUnit);
                            Unit_RecordAiOutcomeAdjustmentRequest(b->sourceUnit);
                        }
                        if (previewMode != 0) effectResult->outcomeFlags = previewOutcomeFlags;
                        unitOutcomeHookPending = 1;
                        goto l14ac;
                    }
                }
                goto l14ac;
            }
        }
    }
l14ac:
    if (previewMode != 0) { passesHitGate = 1; goto lok; }
    hitChancePercent = *hitChanceSlot;
    if (hitChancePercent >= 0x64) { passesHitGate = 1; goto lok; }
    if (hitChancePercent != 0) { if (UnitActor_TestPercentChance(effectTargetUnit, hitChancePercent) != 0) goto lone; }
    passesHitGate = 0;
    goto lok;
lone:
    passesHitGate = 1;
lok:
    if (b->controlBits.preserveComputedHitGate == 0) {
        hitChancePercent = *hitChanceSlot;
        if (hitChancePercent == 0) passesHitGate = 0;
        if (hitChancePercent >= 0x64) passesHitGate = 1;
    }
    if (passesHitGate == 0 && reactionRequiresSuccessfulHit != 0) {
        unitOutcomeHookPending = 0;
        effectResult->effectIndexAndFlags &= ~0x400;
        secondaryResourceSplitEnabled = 0;
    }
    if (operationFunctionIndex == 0) goto l197c;
    if (passesHitGate == 0) {
        if (previewMode != 0) goto l197c;
        MI_CpuFill8(b->g + 0x4c0 + 0xc000, 0, 0xc);
        MI_CpuFill8(b->g + 0xb4 + 0xc400, 0, 0xc);
        if (BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, operationFunctionIndex, gBattleEffectUnsuccessfulOperationArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId, 1, *(u32 *)(effectValueBase + resultByteOffset)) & 0x2000)
            effectResult->outcomeFlags |= 0x2000;
        goto l197c;
    } else if (passesHitGate != 0) {
        *(u16 *)(b->g + 0xc400 + 0xae) = 1 << abilityEffectIndex;
    }
    effectResult->outcomeFlags = 0;
    v30 = Unit_TestFlag(effectTargetUnit, 1);
    MI_CpuFill8(b->g + 0x4c0 + 0xc000, 0, 0xc);
    MI_CpuFill8(b->g + 0xb4 + 0xc400, 0, 0xc);
    Unit_SelfCopyTwelveByteBuffer(&buf, effectTargetUnit);
    if (secondaryResourceSplitEnabled != 0 && operationFunctionIndex == 1) {
        s32 secondaryResourceRemainder;
        operationFunctionIndex = 3;
        secondaryResourceRemainder = Unit_GetProperty(effectTargetUnit, 0x1f) - operationValue;
        if (secondaryResourceRemainder >= 0) {
            secondaryResourceOverflowValue = 0;
        } else {
            operationValue += secondaryResourceRemainder;
            secondaryResourceOverflowValue = -secondaryResourceRemainder;
        }
    }
    if (operationFunctionIndex == 0xa7) effectResult->effectIndexAndFlags |= 0x20;
    if (operationFunctionIndex == 0xa9) {
        effectResult->effectIndexAndFlags |= 0x200;
    } else if (v58 != 0 && previewMode == 0 && Ability_HasBeyondUnitRelocationOperation(b->abilityId) != 0) {
        v58 = 0;
        BitArray_Set(b->g + 0xb4 + 0xc400, 0xe, 1);
        effectResult->outcomeFlags |= 0x10;
    }
    if (operationFunctionIndex == 0xa8) effectResult->effectIndexAndFlags |= 0x100;
    v34 = 0;
    if (v68 == 0) v34 = Unit_IsFlagFiveSet(effectTargetUnit);
    effectResult->outcomeFlags |= BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, operationFunctionIndex, gBattleEffectPrimaryOperationArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId, previewMode, operationValue);
    if (secondaryResourceSplitEnabled != 0) {
        if ((s32)secondaryResourceOverflowValue > 0) {
            u32 remainderOutcomeFlags;
            remainderResultByteOffset = effectResultCount * 0x2c;
            remainderOutcomeFlags = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, 1, gBattleEffectRemainderOperationArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId, previewMode, secondaryResourceOverflowValue);
            *(u32 *)(effectResultBuffer + remainderResultByteOffset) |= remainderOutcomeFlags;
            *(u32 *)(effectResultBuffer + remainderResultByteOffset) &= ~8;
        }
    }
    if (effectResult->outcomeFlags != 0) eligibilityAndHitChanceOverrideActive = 0;
    if (previewMode == 0 && v30 == 0) {
        if (v34 == 0) {
            if (Unit_CanTriggerEquipmentRecovery(effectTargetUnit) == 0) goto l18ac;
            if (v68 != 0) goto l18ac;
        }
        if (Unit_TestFlag(effectTargetUnit, 1) != 0) {
            u32 effectIndexAndFlags = effectResult->effectIndexAndFlags;
            if (((effectIndexAndFlags << 25) >> 31) == 0) {
                effectResult->effectIndexAndFlags = effectIndexAndFlags | 0x40;
                if (v34 == 0) {
                    if (Unit_CanTriggerEquipmentRecovery(effectTargetUnit) != 0) {
                        Unit_RecordEquipmentRecoveryUse(effectTargetUnit);
                        effectResult->effectIndexAndFlags |= 0x80;
                    }
                }
            }
        }
    }
l18ac:
    {
        effectResultForFlagCopy = (AbilityEffectResultRecordView *)(effectResultBuffer + effectResultCount * 0x2c);
        MI_CpuCopy8(b->g + 0x4c0 + 0xc000, (u8 *)effectResultForFlagCopy + 0x1c, 0xc);
        MI_CpuCopy8(b->g + 0xb4 + 0xc400, (u8 *)effectResultForFlagCopy + 0x10, 0xc);
    }
    battleContextForEntryHook = b->g;
    if ((*(u32 *)(battleContextForEntryHook + 0xc930) & 0x40000000) == 0) {
        if (b->controlBits.entryFunctionHookSuppressed == 0 && previewMode == 0 && b->controlBits.f1 != 0) {
            if (BattleScript_CallEntryFunctionWithArguments(battleContextForEntryHook + 0x94 + 0xc400, b->sourceUnit, effectTargetUnit, b->abilityId, *(u32 *)(effectValueBase + resultByteOffset), effectResult->outcomeFlags & ~0x1000, reactionAbilityId, operationFunctionIndex) != 0)
                G32(0xc930) |= 8;
        }
    }
l197c:
    if (previewMode != 0 && eligibilityFunctionIndex == 0x25) {
        if (effectValueFunctionIndex == 0x60 || effectValueFunctionIndex == 0x17 || effectValueFunctionIndex == 0x13) effectResult->effectIndexAndFlags |= 0x1000;
    }
    BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, 0x4005, gBattleEffectUnitPairHookArgumentFormat, b->sourceUnit, effectTargetUnit);
    if (previewMode == 0 && ((V40 *)abilityRecordAddress)->u.s.b24 != 0 && effectTargetUnit != 0) {
        if (Unit_HaveDifferentUnitFlagsBit0(b->sourceUnit, effectTargetUnit) != 0) {
            if ((BattleResult_GetOutcomeFlags(effectResultBuffer + resultByteOffset, 1) & 7) == 2) {
                Unit_RecordAiFilterModeOneReclassificationBlock(effectTargetUnit);
                if (b->sourceUnit != 0) Unit_RecordAiOutcomeAdjustmentRequest(b->sourceUnit);
            }
        }
    }
    effectResult->effectIndexAndFlags = (effectResult->effectIndexAndFlags & ~0xf) | (abilityEffectIndex & 0xf);
    effectResultCount++;
    if (b->controlBits.selfEffectPass == 0) {
        *(u16 *)(b->g + 0xc400 + 0xac) = effectResultCount;
    } else {
        *(s16 *)(b->g + 0xc400 + 0xac) += 1;
    }
lnext:
    abilityEffectIndex++;
lcond:
    if (abilityEffectIndex < 4) goto lbody;
lexit:
    if (previewMode == 0 && unitOutcomeHookPending != 0) {
        if (BattleScript_CallUnitOutcomeHook(b->g + 0x94 + 0xc400, effectTargetUnit) != 0) G32(0xc930) |= 8;
    }
    if (previewMode == 0 && b->controlBits.selfEffectPass == 0) {
        BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, 0x4006, gBattleEffectCompletionHookArgumentFormat, b->sourceUnit, effectTargetUnit, b->abilityId);
    }
    if (b->sourceUnit != 0) {
        u8 *sourceBattleSlot = (u8 *)Unit_GetProperty(b->sourceUnit, 1);
        sourceBattleSlot[8] = savedSourceTileX;
        sourceBattleSlot[9] = savedSourceTileY;
    }
    if (b->targetUnit != 0) {
        u8 *targetBattleSlot = (u8 *)Unit_GetProperty(b->targetUnit, 1);
        targetBattleSlot[8] = savedTargetTileX;
        targetBattleSlot[9] = savedTargetTileY;
    }
    return effectResultCount;
}
