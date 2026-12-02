#include "types.h"
typedef struct {
    u32 battleContext, sourceUnit, targetUnit;
    u16 abilityId, reactionCheckAbilityId;
    u8 sourceTileX, sourceTileY, targetTileX, targetTileY;
    u32 effectValueScaleFx12;
    u32 previewMode : 1;
    u32 f1 : 1;
    u32 selfEffectPass : 1;
    u32 allowEligibilityRetry : 1;
    u32 initialEligibilityAndHitChanceOverride : 1;
} AiTargetOutcomeCalculationInputView;
typedef struct { AiTargetOutcomeCalculationInputView calculationInput; u8 effectResultBuffer[0xb0]; } AiTargetOutcomeWorkspaceView;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern u32 Battle_GetContext(void);
extern u32 Battle_CalculateAbilityEffectResults(void *, AiTargetOutcomeCalculationInputView *);
extern s32 BattleResult_IsAiTargetOutcomeAllowed(void *a, s32 b);
s32 Battle_CalculateAndTestAbilityTargetOutcome(u32 targetUnit, u32 sourceUnit, u16 abilityId)
{
    AiTargetOutcomeWorkspaceView calculationWorkspace;
    u32 targetTileY, targetTileX, sourceTileY, sourceTileX, battleContext;
    MI_CpuFill8(calculationWorkspace.effectResultBuffer, 0, 0xb0);
    targetTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    targetTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    sourceTileY = Unit_GetBattleSlotProperty(sourceUnit, 0x2f);
    sourceTileX = Unit_GetBattleSlotProperty(sourceUnit, 0x2e);
    battleContext = Battle_GetContext();
    MI_CpuFill8(&calculationWorkspace.calculationInput, 0, 0x1c);
    calculationWorkspace.calculationInput.effectValueScaleFx12 = 0x1000;
    calculationWorkspace.calculationInput.previewMode = 1;
    calculationWorkspace.calculationInput.f1 = 0;
    calculationWorkspace.calculationInput.selfEffectPass = 0;
    calculationWorkspace.calculationInput.allowEligibilityRetry = 0;
    calculationWorkspace.calculationInput.initialEligibilityAndHitChanceOverride = 0;
    calculationWorkspace.calculationInput.battleContext = battleContext;
    calculationWorkspace.calculationInput.sourceUnit = sourceUnit;
    calculationWorkspace.calculationInput.targetUnit = targetUnit;
    calculationWorkspace.calculationInput.sourceTileX = sourceTileX;
    calculationWorkspace.calculationInput.sourceTileY = sourceTileY;
    calculationWorkspace.calculationInput.targetTileX = targetTileX;
    calculationWorkspace.calculationInput.targetTileY = targetTileY;
    calculationWorkspace.calculationInput.abilityId = abilityId;
    calculationWorkspace.calculationInput.reactionCheckAbilityId = abilityId;
    return BattleResult_IsAiTargetOutcomeAllowed(calculationWorkspace.effectResultBuffer, Battle_CalculateAbilityEffectResults(calculationWorkspace.effectResultBuffer, &calculationWorkspace.calculationInput));
}
