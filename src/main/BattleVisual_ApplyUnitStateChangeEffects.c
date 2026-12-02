#include "battle_context.h"
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *Unit_GetProperty(s32, s32);
extern void EfxCommon_CreateSingleTargetInstance(u32);
extern void UnitActorManager_QueueMarkedActorFadeIns(void *);
extern void BattleVisual_QueueUnitFlagIndicators(s32, s32, s32);
extern s32 BitArray_Test(s32, s32);
extern void UnitActor_QueueScaledAnimationSwitchByUnit(s32, s32, s32);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_QueueStateAnimationByUnit(void *, s32, s32);
extern void UnitActor_SetPaletteDesaturationEnabledByUnit(s32, s32);
extern void UnitActor_ConfigureVisibilityAndAlphaByUnit(s32, s32);
extern void UnitActor_SetAlphaByUnit(s32, s32);
extern void UnitActor_SetVisibleByUnit(s32, s32);
extern u32 Unit_GetBattleSlotProperty(s32, s32);
extern void BattleVisual_QueueUnitActionAnimation(s32, s32, s32, u32, u16, s32, s32);
extern void UnitActor_QueueFadeByUnit(s32, s32, s32);
extern void BattleVisual_QueueIndicatorAboveUnit(s32, s32);
s32 BattleVisual_ApplyUnitStateChangeEffects(BattleContext *battleContext, s32 unit, s32 referenceUnit, s32 unitFlagAdditionBits, s32 unitFlagRemovalBits, u32 stepFlags, u32 operationOutcomeFlags, s32 a7, u16 animationId, s32 j, s32 createSingleTargetEffect, s32 *stateChangeFlagsOut)
{
    s32 fadeRequestIssued = 0;
    MI_CpuFill8(stateChangeFlagsOut, fadeRequestIssued, 8);
    if (createSingleTargetEffect != 0) EfxCommon_CreateSingleTargetInstance((u8)Unit_GetProperty(unit, 2));
    if (operationOutcomeFlags & 0x80) UnitActorManager_QueueMarkedActorFadeIns((u8 *)&battleContext->actorManager);
    if (!(stepFlags & 0x4000)) {
        BattleVisual_QueueUnitFlagIndicators(unitFlagAdditionBits, unit, referenceUnit);
        if (BitArray_Test(unitFlagAdditionBits, 0xb) != 0) {
            UnitActor_QueueScaledAnimationSwitchByUnit(unit, 1, a7);
            stateChangeFlagsOut[0] = 1;
        }
        if (BitArray_Test(unitFlagRemovalBits, 0xb) != 0) UnitActor_QueueScaledAnimationSwitchByUnit(unit, 0, a7);
        if (BitArray_Test(unitFlagAdditionBits, 9) != 0) {
            UnitActor_QueueStateAnimationByUnit((u8 *)&Battle_GetContext()->actorManager, unit, 1);
            UnitActor_SetPaletteDesaturationEnabledByUnit(unit, 1);
            stateChangeFlagsOut[1] = 1;
        }
        if (BitArray_Test(unitFlagRemovalBits, 9) != 0) {
            UnitActor_SetPaletteDesaturationEnabledByUnit(unit, 0);
            stateChangeFlagsOut[1] = 1;
        }
        if (BitArray_Test(unitFlagRemovalBits, 0xe) != 0) {
            UnitActor_ConfigureVisibilityAndAlphaByUnit(unit, 0);
            UnitActor_SetAlphaByUnit(unit, 0x1f);
            UnitActor_SetVisibleByUnit(unit, 1);
        }
    }
    if (stepFlags & 0x8000) {
        u32 facing;
        fadeRequestIssued = 1;
        facing = Unit_GetBattleSlotProperty(unit, 0x30);
        BattleVisual_QueueUnitActionAnimation(referenceUnit, unit, 0, (u8)facing, animationId, 0, fadeRequestIssued);
        UnitActor_QueueFadeByUnit(unit, 0x10, 0);
    }
    if (stepFlags & 0x1000) BattleVisual_QueueIndicatorAboveUnit(unit, 4);
    if (stepFlags & 0x800) BattleVisual_QueueIndicatorAboveUnit(unit, 5);
    if (j == 0 && (stepFlags & 0x80)) BattleVisual_QueueIndicatorAboveUnit(unit, 2);
    if (operationOutcomeFlags & 0x80000) BattleVisual_QueueIndicatorAboveUnit(unit, 6);
    if (operationOutcomeFlags & 0x100000) BattleVisual_QueueIndicatorAboveUnit(unit, 7);
    if (operationOutcomeFlags & 0x200000) BattleVisual_QueueIndicatorAboveUnit(unit, 8);
    if (operationOutcomeFlags & 0x400000) BattleVisual_QueueIndicatorAboveUnit(unit, 9);
    if (operationOutcomeFlags & 0x800000) BattleVisual_QueueIndicatorAboveUnit(referenceUnit, 0xa);
    if (operationOutcomeFlags & 0x1000000) BattleVisual_QueueIndicatorAboveUnit(unit, 0xb);
    if (operationOutcomeFlags & 0x2000000) BattleVisual_QueueIndicatorAboveUnit(unit, 0xc);
    return fadeRequestIssued;
}
