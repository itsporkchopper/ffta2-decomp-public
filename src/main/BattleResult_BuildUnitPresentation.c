#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
extern s32 Unit_TestFlag(u32 unit, u32 flagIndex);
extern s32 Battle_FindUnitFollowupAction(u32 stateChangeAndFollowupContext, u32 unit);
extern s32 abs(s32 value);
extern s32 BattleResult_UsesBasicAttackResourceRecovery(u32 abilityId, u32 weaponItemId);
extern s16 BattleCalc_CallFunction(void *calculationContext, u32 programClassIndex, u32 functionIndex, const void *argumentFormat, u32 d, u32 e, u32 f, u32 g, u32 h);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u32 BattleResult_GetOutcomeFlags(void *effectResults, s32 effectResultCount);
typedef struct { u8 pad[0x20]; u32 b0 : 2; u32 b2 : 1; } CB;
extern CB *AbilityData_GetRecord(u32 abilityId);
extern s32 Unit_GetDataProperty(u32 unit, u32 propertyId);
extern s32 BattleScript_CallUnitPresentationFallbackHook(void *entryScriptContext, u32 sourceUnit, u32 presentationUnit, u32 abilityId);
extern const u8 gBattleResultFirstValueChannelOperationArgumentFormat[];
extern const u8 gBattleResultSecondValueChannelOperationArgumentFormat[];

typedef struct { u8 valueChannel; u8 valueOperation; s16 valueMagnitude; } UnitPresentationValueEntry;
typedef struct {
    u32 outcomeFlags;
    u32 hitChancePercent;
    u32 effectValue;
    u32 operationFunctionIndex;
    u32 w10[3];
    u32 w1c[3];
    struct { u32 pad0 : 4; u32 selfEffectRecord : 1; u32 pad5 : 5; u32 b10 : 1; u32 b11 : 1; } effectIndexAndFlags;
} UnitPresentationEffectResultView;
typedef struct { u16 valueEntryCount : 8; u16 hi : 8; } UnitPresentationValueCountBitsView;
typedef struct {
    u32 outcomeFlags;
    u16 presentationFlags;
    u16 weaponId;
    u16 valueCountAndFlags;
    u16 presentationAnimationId;
    UnitPresentationValueEntry valueEntries[4];
    u32 w1c[3];
    u32 w28[3];
} UnitPresentationPrefixView;

void BattleResult_BuildUnitPresentation(u8 *battleContext, UnitPresentationPrefixView *presentationOut, UnitPresentationEffectResultView *effectResults, s32 effectResultCount, u16 resultAnimationId, u16 emptyResultAnimationId, u32 selfEffectPass, u32 secondaryPresentationPhase, u32 sourceUnit, u32 presentationUnit, u16 weaponItemId, u32 abilityId, u16 commandId, u32 stateChangeAndFollowupContext, u32 fallbackHookEnabled)
{
    s32 effectResultIndex;
    s32 phaseSearchIndex;
    s32 valueIsNegative;
    s32 noIncludedOutcome;
    s32 flagB;
    s32 suppressResultAnimation = 0;
    UnitPresentationEffectResultView *effectResult;
    u32 aggregateOutcomeFlags;
    CB *abilityRecord;
    s32 valueEntryIndex;
    u32 flagWordIndex;

    if (Unit_TestFlag(presentationUnit, 0x18) != 0 || Unit_TestFlag(presentationUnit, 9) != 0) suppressResultAnimation = 1;
    effectResultIndex = 0;
    flagB = 0;
    noIncludedOutcome = 1;
    if (secondaryPresentationPhase != 0) {
        phaseSearchIndex = 0;
        goto c1;
    b1:
        if (*(u32 *)((u8 *)effectResults + phaseSearchIndex * 0x2c) & 0x2000) {
            effectResultIndex = phaseSearchIndex;
            goto cond;
        }
        phaseSearchIndex++;
    c1:
        if (phaseSearchIndex < effectResultCount) goto b1;
    }
    goto cond;
body:
    effectResult = &effectResults[effectResultIndex];
    if (secondaryPresentationPhase == 0) {
        if (effectResult->outcomeFlags & 0x2000) goto done;
    }
    presentationOut->presentationAnimationId = 0xff;
    presentationOut->outcomeFlags = presentationOut->outcomeFlags | effectResult->outcomeFlags;
    valueIsNegative = 0;
    if (effectResult->effectIndexAndFlags.b10) {
        if (Battle_FindUnitFollowupAction(stateChangeAndFollowupContext, presentationUnit) == 0) presentationOut->valueCountAndFlags |= 0x400;
    }
    flagB = flagB | effectResult->effectIndexAndFlags.b11;
    if (selfEffectPass == 0) {
        if (effectResult->effectIndexAndFlags.selfEffectRecord) goto next;
    } else {
        if (effectResult->effectIndexAndFlags.selfEffectRecord == 0) goto next;
    }
    if ((effectResult->outcomeFlags & ~0x2000) == 0) goto next;
    noIncludedOutcome = 0;
    if (effectResult->outcomeFlags & 4) presentationOut->presentationFlags |= 9;
    if (effectResult->outcomeFlags & 8) presentationOut->presentationFlags |= 0x11;
    if (effectResult->outcomeFlags & 0x8000) {
        suppressResultAnimation = 1;
        presentationOut->presentationFlags |= 0x4000;
    }
    if (effectResult->outcomeFlags & 0x4000) presentationOut->presentationFlags |= 0x8000;
    if (effectResult->outcomeFlags & 0xc) {
        presentationOut->valueEntries[((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount].valueMagnitude = effectResult->effectValue;
        if (effectResult->outcomeFlags & 1) presentationOut->valueEntries[((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount].valueOperation = 1;
        else presentationOut->valueEntries[((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount].valueOperation = 2;
        if ((effectResult->outcomeFlags & 4) && (effectResult->outcomeFlags & 8)) presentationOut->valueEntries[((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount].valueChannel = 2;
        else if (effectResult->outcomeFlags & 4) presentationOut->valueEntries[((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount].valueChannel = 1;
        else if (effectResult->outcomeFlags & 8) presentationOut->valueEntries[((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount].valueChannel = 2;
        valueEntryIndex = ((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount;
        if (presentationOut->valueEntries[valueEntryIndex].valueMagnitude < 0) valueIsNegative = 1;
        if (valueIsNegative != 0) {
            switch (presentationOut->valueEntries[valueEntryIndex].valueOperation) {
            case 1: presentationOut->valueEntries[valueEntryIndex].valueOperation = 2; break;
            case 2: presentationOut->valueEntries[valueEntryIndex].valueOperation = 1; break;
            }
            valueEntryIndex = ((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount;
            presentationOut->valueEntries[valueEntryIndex].valueMagnitude = abs(presentationOut->valueEntries[valueEntryIndex].valueMagnitude);
        }
        if (commandId == 0 && sourceUnit != 0 && BattleResult_UsesBasicAttackResourceRecovery(abilityId, weaponItemId) != 0) {
            if (effectResult->outcomeFlags & 4) {
                BattleCalc_CallFunction(battleContext + 0x6c + 0xc400, 0, 0x11, gBattleResultFirstValueChannelOperationArgumentFormat, presentationUnit, sourceUnit, 0x31f, 0, abs(presentationOut->valueEntries[((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount].valueMagnitude));
                presentationOut->valueCountAndFlags |= 0x200;
            }
            if (effectResult->outcomeFlags & 8) {
                BattleCalc_CallFunction(battleContext + 0x6c + 0xc400, 0, 0x12, gBattleResultSecondValueChannelOperationArgumentFormat, presentationUnit, sourceUnit, 0x31f, 0, abs(presentationOut->valueEntries[((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount].valueMagnitude));
                presentationOut->valueCountAndFlags |= 0x200;
            }
        }
        ((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount = ((UnitPresentationValueCountBitsView *)&presentationOut->valueCountAndFlags)->valueEntryCount + 1;
    }
    if (effectResult->outcomeFlags & 1) presentationOut->presentationFlags |= 2;
    if (effectResult->outcomeFlags & 2) presentationOut->presentationFlags |= 4;
    if (effectResult->outcomeFlags & 0x20) presentationOut->presentationFlags |= 0x40;
    if (effectResult->outcomeFlags & 0x200) presentationOut->presentationFlags |= 0x1000;
    if (effectResult->outcomeFlags & 0x400) presentationOut->presentationFlags |= 0x800;
    if (effectResult->outcomeFlags & 0x800) presentationOut->presentationFlags |= 0x2000;
    if (effectResult->outcomeFlags & 0x20) presentationOut->presentationFlags |= 0x20;
    if (effectResultIndex == 0) {
        MI_CpuCopy8(effectResult->w1c, presentationOut->w28, 0xc);
        MI_CpuCopy8(effectResult->w10, presentationOut->w1c, 0xc);
    } else {
        flagWordIndex = 0;
        goto m1;
    mb1:
        presentationOut->w28[flagWordIndex] |= effectResult->w1c[flagWordIndex];
        flagWordIndex++;
    m1:
        if (flagWordIndex < 3) goto mb1;
        flagWordIndex = 0;
        goto m2;
    mb2:
        presentationOut->w1c[flagWordIndex] |= effectResult->w10[flagWordIndex];
        flagWordIndex++;
    m2:
        if (flagWordIndex < 3) goto mb2;
    }
next:
    effectResultIndex++;
cond:
    if (effectResultIndex < effectResultCount) goto body;
done:
    presentationOut->presentationAnimationId = resultAnimationId;
    aggregateOutcomeFlags = BattleResult_GetOutcomeFlags(effectResults, effectResultCount);
    switch (resultAnimationId < 0xff) {
    default:
        abilityRecord = AbilityData_GetRecord(abilityId);
        switch (aggregateOutcomeFlags & 7) {
        case 2:
            if (aggregateOutcomeFlags & 8) {
                presentationOut->presentationAnimationId = 0x18;
                if (aggregateOutcomeFlags & 0x40) presentationOut->presentationAnimationId = 3;
            }
            if (abilityRecord->b2 == 0) {
                if (Unit_GetDataProperty(presentationUnit, 0x8b) != 0) {
                    if (presentationOut->presentationAnimationId == 0x13) presentationOut->presentationAnimationId = 0x18;
                }
            }
            if (abilityId >= 0x289 && abilityId <= 0x289 + 0xc) presentationOut->presentationAnimationId = 0x18;
            break;
        case 1:
            if ((aggregateOutcomeFlags & 8) == 0) presentationOut->presentationAnimationId = 0x13;
            break;
        }
        if (suppressResultAnimation != 0) presentationOut->presentationAnimationId = 0xff;
            break;
    case 0:
        break;
    }
    if (noIncludedOutcome == 0) return;
    presentationOut->presentationFlags |= 0x80;
    presentationOut->presentationAnimationId = emptyResultAnimationId;
    if (flagB != 0) presentationOut->presentationAnimationId = 0x17;
    if (fallbackHookEnabled != 0) {
        if (BattleScript_CallUnitPresentationFallbackHook(battleContext + 0x94 + 0xc400, sourceUnit, presentationUnit, abilityId) != 0) {
            *(u32 *)(battleContext + 0xc930) |= 8;
        }
    }
}
