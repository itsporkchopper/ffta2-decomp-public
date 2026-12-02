#include "types.h"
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
} BattleAbilityEffectCalculationInput;
extern s32 Unit_GetBattleSlotProperty(void *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Battle_CalculateAbilityEffectResults(void *, void *);
extern s32 BattleResult_HasSecondaryPresentationPhase(void *, s32);
extern s32 BattleResult_HasKindFourNotificationRequest(void *, s32);
s32 Battle_GetAbilityTargetResultClass(void *battleContext, u16 abilityId, void *sourceUnit, void *targetUnit)
{
    BattleAbilityEffectCalculationInput calculationInput;
    u8 effectResultBuffer[0xb0];
    s32 effectResultCount;
    u8 targetTileY, targetTileX, sourceTileY, sourceTileX;
    targetTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    targetTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    sourceTileY = Unit_GetBattleSlotProperty(sourceUnit, 0x2f);
    sourceTileX = Unit_GetBattleSlotProperty(sourceUnit, 0x2e);
    MI_CpuFill8(&calculationInput, 0, 0x1c);
    calculationInput.effectValueScaleFx12 = 0x1000;
    calculationInput.previewMode = 1;
    calculationInput.b = 1;
    calculationInput.selfEffectPass = 0;
    calculationInput.retryEligibilityWithClearedUnitFlags = 0;
    calculationInput.initialEligibilityAndHitChanceOverride = 0;
    calculationInput.battleContext = battleContext;
    calculationInput.sourceUnit = sourceUnit;
    calculationInput.targetUnit = targetUnit;
    calculationInput.sourceTileX = sourceTileX;
    calculationInput.sourceTileY = sourceTileY;
    calculationInput.targetTileX = targetTileX;
    calculationInput.targetTileY = targetTileY;
    calculationInput.abilityId = abilityId;
    calculationInput.reactionCheckAbilityId = abilityId;
    effectResultCount = Battle_CalculateAbilityEffectResults(effectResultBuffer, &calculationInput);
    if (effectResultCount == 0) return 0;
    if (BattleResult_HasSecondaryPresentationPhase(effectResultBuffer, effectResultCount) != 0) return 2;
    if (BattleResult_HasKindFourNotificationRequest(effectResultBuffer, effectResultCount) != 0) return 3;
    return 1;
}
