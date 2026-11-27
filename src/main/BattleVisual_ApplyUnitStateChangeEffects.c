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
s32 BattleVisual_ApplyUnitStateChangeEffects(u8 *g, s32 a1, s32 a2, s32 a3, s32 a4, u32 a5, u32 a6, s32 a7, u16 a8, s32 a9, s32 a10, s32 *o)
{
    s32 r = 0;
    MI_CpuFill8(o, r, 8);
    if (a10 != 0) EfxCommon_CreateSingleTargetInstance((u8)Unit_GetProperty(a1, 2));
    if (a6 & 0x80) UnitActorManager_QueueMarkedActorFadeIns(g + 0x1b8 + 0x9c00);
    if (!(a5 & 0x4000)) {
        BattleVisual_QueueUnitFlagIndicators(a3, a1, a2);
        if (BitArray_Test(a3, 0xb) != 0) {
            UnitActor_QueueScaledAnimationSwitchByUnit(a1, 1, a7);
            o[0] = 1;
        }
        if (BitArray_Test(a4, 0xb) != 0) UnitActor_QueueScaledAnimationSwitchByUnit(a1, 0, a7);
        if (BitArray_Test(a3, 9) != 0) {
            UnitActor_QueueStateAnimationByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, a1, 1);
            UnitActor_SetPaletteDesaturationEnabledByUnit(a1, 1);
            o[1] = 1;
        }
        if (BitArray_Test(a4, 9) != 0) {
            UnitActor_SetPaletteDesaturationEnabledByUnit(a1, 0);
            o[1] = 1;
        }
        if (BitArray_Test(a4, 0xe) != 0) {
            UnitActor_ConfigureVisibilityAndAlphaByUnit(a1, 0);
            UnitActor_SetAlphaByUnit(a1, 0x1f);
            UnitActor_SetVisibleByUnit(a1, 1);
        }
    }
    if (a5 & 0x8000) {
        u32 c;
        r = 1;
        c = Unit_GetBattleSlotProperty(a1, 0x30);
        BattleVisual_QueueUnitActionAnimation(a2, a1, 0, (u8)c, a8, 0, r);
        UnitActor_QueueFadeByUnit(a1, 0x10, 0);
    }
    if (a5 & 0x1000) BattleVisual_QueueIndicatorAboveUnit(a1, 4);
    if (a5 & 0x800) BattleVisual_QueueIndicatorAboveUnit(a1, 5);
    if (a9 == 0 && (a5 & 0x80)) BattleVisual_QueueIndicatorAboveUnit(a1, 2);
    if (a6 & 0x80000) BattleVisual_QueueIndicatorAboveUnit(a1, 6);
    if (a6 & 0x100000) BattleVisual_QueueIndicatorAboveUnit(a1, 7);
    if (a6 & 0x200000) BattleVisual_QueueIndicatorAboveUnit(a1, 8);
    if (a6 & 0x400000) BattleVisual_QueueIndicatorAboveUnit(a1, 9);
    if (a6 & 0x800000) BattleVisual_QueueIndicatorAboveUnit(a2, 0xa);
    if (a6 & 0x1000000) BattleVisual_QueueIndicatorAboveUnit(a1, 0xb);
    if (a6 & 0x2000000) BattleVisual_QueueIndicatorAboveUnit(a1, 0xc);
    return r;
}
