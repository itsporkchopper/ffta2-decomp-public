#include "types.h"
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *Unit_GetProperty(s32, s32);
extern void EfxCommon_CreateSingleTargetInstance(u32);
extern void UnitActorManager_QueueMarkedActorFadeIns(void *);
extern void BattleVisual_QueueUnitFlagIndicators(s32, s32, s32);
extern s32 BitArray_Test(s32, s32);
extern void UnitActor_QueueScaledAnimationSwitchByUnit(s32, s32, s32);
extern void *Battle_GetContext(void);
extern void UnitActor_QueueStateAnimationByUnit(void *, s32, s32);
extern void UnitActor_SetPaletteDesaturationEnabledByUnit(s32, s32);
extern void UnitActor_ConfigureVisibilityAndAlphaByUnit(s32, s32);
extern void UnitActor_SetAlphaByUnit(s32, s32);
extern void UnitActor_SetVisibleByUnit(s32, s32);
extern u32 Unit_GetBattleSlotProperty(s32, s32);
extern void BattleVisual_QueueUnitActionAnimation(s32, s32, s32, u32, u16, s32, s32);
extern void UnitActor_QueueFadeByUnit(s32, s32, s32);
extern void BattleVisual_QueueIndicatorAboveUnit(s32, s32);
s32 BattleVisual_ApplyUnitStateChangeEffects(u8 *battleContext, s32 unit, s32 referenceUnit, s32 a3, s32 a4, u32 a5, u32 a6, s32 a7, u16 animationId, s32 a9, s32 createSingleTargetEffect, s32 *stateChangeFlagsOut)
{
    s32 fadeRequestIssued = 0;
    MI_CpuFill8(stateChangeFlagsOut, fadeRequestIssued, 8);
    if (createSingleTargetEffect != 0) EfxCommon_CreateSingleTargetInstance((u8)Unit_GetProperty(unit, 2));
    if (a6 & 0x80) UnitActorManager_QueueMarkedActorFadeIns(battleContext + 0x1b8 + 0x9c00);
    if (!(a5 & 0x4000)) {
        BattleVisual_QueueUnitFlagIndicators(a3, unit, referenceUnit);
        if (BitArray_Test(a3, 0xb) != 0) {
            UnitActor_QueueScaledAnimationSwitchByUnit(unit, 1, a7);
            stateChangeFlagsOut[0] = 1;
        }
        if (BitArray_Test(a4, 0xb) != 0) UnitActor_QueueScaledAnimationSwitchByUnit(unit, 0, a7);
        if (BitArray_Test(a3, 9) != 0) {
            UnitActor_QueueStateAnimationByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, unit, 1);
            UnitActor_SetPaletteDesaturationEnabledByUnit(unit, 1);
            stateChangeFlagsOut[1] = 1;
        }
        if (BitArray_Test(a4, 9) != 0) {
            UnitActor_SetPaletteDesaturationEnabledByUnit(unit, 0);
            stateChangeFlagsOut[1] = 1;
        }
        if (BitArray_Test(a4, 0xe) != 0) {
            UnitActor_ConfigureVisibilityAndAlphaByUnit(unit, 0);
            UnitActor_SetAlphaByUnit(unit, 0x1f);
            UnitActor_SetVisibleByUnit(unit, 1);
        }
    }
    if (a5 & 0x8000) {
        u32 facing;
        fadeRequestIssued = 1;
        facing = Unit_GetBattleSlotProperty(unit, 0x30);
        BattleVisual_QueueUnitActionAnimation(referenceUnit, unit, 0, (u8)facing, animationId, 0, fadeRequestIssued);
        UnitActor_QueueFadeByUnit(unit, 0x10, 0);
    }
    if (a5 & 0x1000) BattleVisual_QueueIndicatorAboveUnit(unit, 4);
    if (a5 & 0x800) BattleVisual_QueueIndicatorAboveUnit(unit, 5);
    if (a9 == 0 && (a5 & 0x80)) BattleVisual_QueueIndicatorAboveUnit(unit, 2);
    if (a6 & 0x80000) BattleVisual_QueueIndicatorAboveUnit(unit, 6);
    if (a6 & 0x100000) BattleVisual_QueueIndicatorAboveUnit(unit, 7);
    if (a6 & 0x200000) BattleVisual_QueueIndicatorAboveUnit(unit, 8);
    if (a6 & 0x400000) BattleVisual_QueueIndicatorAboveUnit(unit, 9);
    if (a6 & 0x800000) BattleVisual_QueueIndicatorAboveUnit(referenceUnit, 0xa);
    if (a6 & 0x1000000) BattleVisual_QueueIndicatorAboveUnit(unit, 0xb);
    if (a6 & 0x2000000) BattleVisual_QueueIndicatorAboveUnit(unit, 0xc);
    return fadeRequestIssued;
}
