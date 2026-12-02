#include "battle_slot.h"

typedef struct BattleAbilityEffectCalculationInput {
    u32 battleContext;
    u32 sourceUnit;
    u32 targetUnit;
    u16 abilityId;
    u16 reactionCheckAbilityId;
    u8 sourceTileX;
    u8 sourceTileY;
    u8 targetTileX;
    u8 targetTileY;
    u32 effectValueScaleFx12;
    u32 previewMode : 1;
    u32 f1 : 1;
    u32 selfEffectPass : 1;
    u32 retryEligibilityWithClearedUnitFlags : 1;
    u32 initialEligibilityAndHitChanceOverride : 1;
} BattleAbilityEffectCalculationInput;

#include "battle_action.h"

extern BattleSlot *Unit_GetProperty(u32, u32);
extern s32 Map_IsTileCellValid(u32, u32);
extern s32 Map_GetMaskedTileFlags(u32, u32);
extern void Unit_SetFlag(u32, u32, u32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Battle_CalculateAbilityEffectResults(void *, void *);

s32 Battle_ApplyUnitResultTileDisplacement(u32 battleContext, BattleUnitResult *unitResult, s32 actingUnit, s8 dx, s32 dy)
{
    BattleUnitResultStep *steps;
    BattleSlot *battleSlot;
    struct {
        BattleAbilityEffectCalculationInput calculationInput;
        u8 effectResultBuffer[0xb0];
    } calculationWorkspace;
    unitResult->steps[0].presentationFlags |= 0x400;
    battleSlot = Unit_GetProperty(unitResult->unit, 1);
    battleSlot->tileX += dx;
    battleSlot->tileY += *(s8 *)&dy;
    steps = unitResult->steps;
    steps[4].resultTileX = battleSlot->tileX;
    steps[4].resultTileY = battleSlot->tileY;
    if (Map_IsTileCellValid(battleSlot->tileX, battleSlot->tileY) == 0 || (Map_GetMaskedTileFlags(battleSlot->tileX, battleSlot->tileY) & 4) != 0) {
        u8 x, y;
        u32 displacedUnit;
        s32 sourceTileY, sourceTileX;
        steps[4].values[0].valueMagnitude = -1;
        Unit_SetFlag(unitResult->unit, 0xe, 0);
        Unit_SetFlag(unitResult->unit, 7, 0);
        Unit_SetFlag(unitResult->unit, 8, 0);
        y = battleSlot->tileY;
        x = battleSlot->tileX;
        sourceTileY = Unit_GetBattleSlotProperty(actingUnit, 0x2f);
        sourceTileX = Unit_GetBattleSlotProperty(actingUnit, 0x2e);
        displacedUnit = unitResult->unit;
        MI_CpuFill8(&calculationWorkspace.calculationInput, 0, 0x1c);
        calculationWorkspace.calculationInput.abilityId = 0xe5;
        calculationWorkspace.calculationInput.effectValueScaleFx12 = 0x1000;
        calculationWorkspace.calculationInput.previewMode = 0;
        calculationWorkspace.calculationInput.f1 = 0;
        calculationWorkspace.calculationInput.selfEffectPass = 0;
        calculationWorkspace.calculationInput.battleContext = battleContext;
        calculationWorkspace.calculationInput.initialEligibilityAndHitChanceOverride = 1;
        calculationWorkspace.calculationInput.retryEligibilityWithClearedUnitFlags = 1;
        calculationWorkspace.calculationInput.sourceUnit = actingUnit;
        calculationWorkspace.calculationInput.reactionCheckAbilityId = 0xe5;
        calculationWorkspace.calculationInput.targetUnit = displacedUnit;
        calculationWorkspace.calculationInput.sourceTileX = sourceTileX;
        calculationWorkspace.calculationInput.sourceTileY = sourceTileY;
        calculationWorkspace.calculationInput.targetTileX = x;
        calculationWorkspace.calculationInput.targetTileY = y;
        Battle_CalculateAbilityEffectResults(calculationWorkspace.effectResultBuffer, &calculationWorkspace.calculationInput);
        Unit_SetFlag(unitResult->unit, 1, 1);
        return 1;
    }
    return 0;
}
