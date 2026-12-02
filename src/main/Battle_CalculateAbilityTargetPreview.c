#include "battle_slot.h"
#include "battle_context.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct {
    void *battleContext;
    void *sourceUnit;
    void *targetUnit;
    u16 abilityId;
    u16 reactionCheckAbilityId;
    u8 sourceTileX, sourceTileY, targetTileX, targetTileY;
    s32 effectValueScaleFx12;
    u32 previewMode : 1;
    u32 b : 1;
    u32 selfEffectPass : 1;
    u32 retryEligibilityWithClearedUnitFlags : 1;
    u32 initialEligibilityAndHitChanceOverride : 1;
} AbilityTargetPreviewCalculationInputs;
typedef struct { u32 pad : 10; u32 b10 : 1; u32 pad2 : 1; u32 negatePreviewValue : 1; } AbilityTargetPreviewEffectMetadataView;
typedef struct { u32 outcomeFlags; s32 hitChancePercent; s32 effectValue; u8 pad[0x1c]; AbilityTargetPreviewEffectMetadataView metadata; } AbilityTargetPreviewEffectResultView;
extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
extern BattleSlot *Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 UnitActor_FindByUnit(void *actorManager, s32 unit);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern void Battle_ConfigureAbilityCalculationFlags(void *battleContext, s32 actingUnit, s32 b, s32 c, s32 fallbackAttackMode, u16 abilityId);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 Battle_CalculateAbilityEffectResults(void *effectResultsOut, void *calculationInputs);
s32 Battle_CalculateAbilityTargetPreview(BattleContext *battleContext, u16 abilityId, s32 actingUnit, s32 targetUnit, s16 *previewPercentOut, s16 *previewValueOut, u8 fallbackTargetTileX, u8 fallbackTargetTileY, s32 footprintModeActive, s32 effectResultBufferAddress, s32 effectResultClearCount)
{
    u8 targetAndSourceTileBytes[4];
    AbilityTargetPreviewCalculationInputs firstPassInputs;
    s32 effectResultIndex;
    u8 secondPassTargetTileX;
    s8 firstPassTargetTileX;
    s32 scannedOutcomeFlags;
    s32 effectResultCount;
    s32 effectResultByteOffset;
    u8 secondPassTargetTileY;
    s32 hitChanceCandidate;
    AbilityTargetPreviewEffectResultView *firstPassResult;
    BattleSlot *sourceBattleSlot;
    u8 firstPassTargetTileY;
    u8 firstPassSourceTileX;
    u8 secondPassSourceTileX;
    AbilityTargetPreviewCalculationInputs secondPassInputs;
    s32 found;
    u8 savedSourceTileX;
    u8 savedSourceTileY;
    u8 firstPassSourceTileY;
    u8 secondPassSourceTileY;
    s32 effectResultClearBytes;
    *previewValueOut = 0;
    *previewPercentOut = 0;
    if (abilityId == 0x15f) {
        *previewValueOut = 0x2710;
        *previewPercentOut = 0xff;
        return 0;
    }
    Unit_GetTilePosition(actingUnit, &targetAndSourceTileBytes[3], &targetAndSourceTileBytes[2]);
    sourceBattleSlot = Unit_GetProperty(actingUnit, 1);
    if (UnitActor_FindByUnit(&battleContext->actorManager, targetUnit) != 0) {
        Unit_GetTilePosition(targetUnit, &targetAndSourceTileBytes[1], &targetAndSourceTileBytes[0]);
    } else {
        targetAndSourceTileBytes[1] = fallbackTargetTileX;
        targetAndSourceTileBytes[0] = fallbackTargetTileY;
    }
    savedSourceTileX = Unit_GetBattleSlotProperty(actingUnit, 0x2e);
    savedSourceTileY = Unit_GetBattleSlotProperty(actingUnit, 0x2f);
    sourceBattleSlot->tileX = targetAndSourceTileBytes[3];
    sourceBattleSlot->tileY = targetAndSourceTileBytes[2];
    Battle_ConfigureAbilityCalculationFlags(battleContext, actingUnit, footprintModeActive, 0, 0, abilityId);
    effectResultClearBytes = (s32)((u32)effectResultClearCount * 0x2cu);
    MI_CpuFill8((void *)effectResultBufferAddress, 0, effectResultClearBytes);
    firstPassTargetTileX = targetAndSourceTileBytes[1];
    firstPassTargetTileY = targetAndSourceTileBytes[0];
    firstPassSourceTileY = targetAndSourceTileBytes[2];
    firstPassSourceTileX = targetAndSourceTileBytes[3];
    MI_CpuFill8(&firstPassInputs, 0, 0x1c);
    firstPassInputs.battleContext = battleContext;
    firstPassInputs.sourceUnit = (void *)actingUnit;
    firstPassInputs.targetUnit = (void *)targetUnit;
    firstPassInputs.abilityId = abilityId;
    firstPassInputs.sourceTileX = firstPassSourceTileX;
    firstPassInputs.sourceTileY = firstPassSourceTileY;
    firstPassInputs.targetTileX = firstPassTargetTileX;
    firstPassInputs.targetTileY = firstPassTargetTileY;
    firstPassInputs.effectValueScaleFx12 = 0x1000;
    firstPassInputs.previewMode = 1;
    firstPassInputs.b = (footprintModeActive == 0);
    firstPassInputs.selfEffectPass = 0;
    firstPassInputs.retryEligibilityWithClearedUnitFlags = 0;
    firstPassInputs.reactionCheckAbilityId = abilityId;
    firstPassInputs.initialEligibilityAndHitChanceOverride = 0;
    effectResultCount = Battle_CalculateAbilityEffectResults((void *)effectResultBufferAddress, &firstPassInputs);
    *previewPercentOut = 0;
    effectResultIndex = 0;
    goto c1;
b1: hitChanceCandidate = *(s32 *)(effectResultBufferAddress + 4 + effectResultIndex * 0x2c);
    effectResultIndex++;
    if (hitChanceCandidate > *previewPercentOut) *previewPercentOut = hitChanceCandidate;
c1: if (effectResultIndex < effectResultCount) goto b1;
    scannedOutcomeFlags = 0;
    found = 0;
    *previewValueOut = 0;
    effectResultIndex = 0;
    goto c2;
b2: effectResultByteOffset = effectResultIndex * 0x2c;
    firstPassResult = (AbilityTargetPreviewEffectResultView *)(effectResultBufferAddress + effectResultByteOffset);
    scannedOutcomeFlags |= *(u32 *)(effectResultBufferAddress + effectResultByteOffset);
    if (firstPassResult->metadata.b10) found = 1;
    if (*(u32 *)(effectResultBufferAddress + effectResultByteOffset) & 0xc) {
        if (*previewValueOut == 0) *previewValueOut = *(s32 *)((u8 *)effectResultBufferAddress + effectResultByteOffset + 8);
        if (firstPassResult->metadata.negatePreviewValue) { s16 previewValueBeforeNegation = *previewValueOut; s16 previewValueNegationMultiplier = -1; *previewValueOut = previewValueBeforeNegation * previewValueNegationMultiplier; }
        goto d2;
    }
    effectResultIndex++;
c2: if (effectResultIndex < effectResultCount) goto b2;
d2:
    if ((scannedOutcomeFlags & 0xc) == 0) *previewValueOut = 0x2711;
    effectResultIndex = 0;
    goto c3;
b3: if (*(u32 *)(effectResultBufferAddress + effectResultIndex * 0x2c) & 0x100) {
        *previewValueOut = 0x2710;
        *previewPercentOut = 0xff;
    }
    effectResultIndex++;
c3: if (effectResultIndex < effectResultCount) goto b3;
    sourceBattleSlot->tileX = savedSourceTileX;
    sourceBattleSlot->tileY = savedSourceTileY;
    Battle_ConfigureAbilityCalculationFlags(battleContext, actingUnit, footprintModeActive, 0, 0, abilityId);
    MI_CpuFill8((void *)effectResultBufferAddress, 0, effectResultClearBytes);
    secondPassTargetTileY = targetAndSourceTileBytes[0];
    secondPassTargetTileX = targetAndSourceTileBytes[1];
    secondPassSourceTileY = targetAndSourceTileBytes[2];
    secondPassSourceTileX = targetAndSourceTileBytes[3];
    MI_CpuFill8(&secondPassInputs, 0, 0x1c);
    secondPassInputs.battleContext = battleContext;
    secondPassInputs.sourceUnit = (void *)actingUnit;
    secondPassInputs.targetUnit = (void *)targetUnit;
    secondPassInputs.abilityId = abilityId;
    secondPassInputs.reactionCheckAbilityId = abilityId;
    secondPassInputs.sourceTileX = secondPassSourceTileX;
    secondPassInputs.sourceTileY = secondPassSourceTileY;
    secondPassInputs.targetTileX = secondPassTargetTileX;
    secondPassInputs.targetTileY = secondPassTargetTileY;
    secondPassInputs.effectValueScaleFx12 = 0x1000;
    secondPassInputs.previewMode = 1;
    secondPassInputs.b = 0;
    secondPassInputs.selfEffectPass = 0;
    secondPassInputs.retryEligibilityWithClearedUnitFlags = 0;
    secondPassInputs.initialEligibilityAndHitChanceOverride = 0;
    effectResultCount = Battle_CalculateAbilityEffectResults((void *)effectResultBufferAddress, &secondPassInputs);
    effectResultIndex = 0;
    goto c4;
b4: ((AbilityTargetPreviewEffectResultView *)(effectResultBufferAddress + effectResultIndex * 0x2c))->metadata.b10 = found;
    effectResultIndex++;
c4: if (effectResultIndex < effectResultCount) goto b4;
    return effectResultCount;
}
