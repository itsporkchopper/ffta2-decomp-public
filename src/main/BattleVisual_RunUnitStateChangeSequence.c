#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } StateChangeSequenceYieldContextView;
typedef struct { u8 pad[0xc90c]; StateChangeSequenceYieldContextView *yieldContext; } StateChangeSequenceBattleContextPrefixView;
typedef struct { s32 scaledAnimationSwitchRequested; s32 paletteDesaturationUpdateRequested; } StateChangeSequenceEffectFlags;
extern const char gBattleUnitStateChangeDropQueryArgumentFormat[];
extern StateChangeSequenceBattleContextPrefixView *Battle_GetContext(void);
extern void BattleVisual_EnsureDisplayRuntime(StateChangeSequenceYieldContextView *);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Unit_GetDirection(s32);
extern void UnitActor_QueueAnimationByUnit(s32, u16, s32, u32, s32);
extern void UnitActor_QueueStateChangeSoundEffectByUnit(s32, s32, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
extern s32 BattleVisual_ApplyUnitStateChangeEffects(void *, s32, s32, s32, s32, s32, s32, s32, u16, s32, s32, StateChangeSequenceEffectFlags *);
extern void UnitActor_QueueAnimationWaitByUnit(s32);
extern void BattleVisual_QueueUnitValueIndicator(s32, s32, s32, s32);
extern void UnitActor_QueueStateAnimationWithFlagsClearedByUnit(void *, s32, s32);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
extern void BattleVisual_ReleaseDisplayRuntime(void);
extern s32 Unit_TestStateFlagOne(s32);
extern s32 Unit_TestFlagSafe(s32, s32);
extern s32 Unit_CanTriggerEquipmentRecovery(s32);
extern void BattleVisual_BeginPresentationContext(void *, s32, StateChangeSequenceYieldContextView *);
extern void *Efx_RequestUnitHideSequenceResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(void *, StateChangeSequenceYieldContextView *);
extern void EfxPool_CreateInstanceFromHandle(void *);
extern u32 Unit_GetProperty(s32, s32);
extern void BattleVisual_RunUnitHideOrEffectSequence(s32, void *, u32, StateChangeSequenceYieldContextView *);
extern void Efx_RequestHandleReleaseThunk(void *);
extern u32 UnitType_FindAbilityEntryIndex(s32, s32);
extern void Battle_ExecuteAndPresentUnitAbility(s32, s32, u32, s32);
extern void Unit_RecordEquipmentRecoveryUse(s32);
extern u32 BattleCalc_CallFunction(void *, s32, s32, const char *, s32);
extern void BattleCalc_Release(void *);
extern void BattleVisual_RequestItemIncrementAndShowDrop(u32, s32, s32, StateChangeSequenceYieldContextView *);
extern void Battle_BuildUnitOrder(void *, s32, s32, s32, s32 *, s32, s32);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_StartUnitStripUnitListTransition(s32 *, s32, s32);
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_Release(void *, void *);
extern void Unit_FinalizeBattleRemoval(s32);
extern void BattleVisual_EndPresentationContext(void *, StateChangeSequenceYieldContextView *, s32, s32, s32);
extern void MenuGraphics_ReloadCachedUnitResources(void);
extern void UnitActor_QueueStateAnimationByUnit(void *, s32, s32);
extern void MenuGraphics_ClearEligibleUnitStripExitMarks(void);
static inline BOOL c400(s32 unit) { return (Unit_GetProperty(unit, 8) & 0x400) != 0; }
static inline BOOL c1(s32 unit) { return (Unit_GetProperty(unit, 8) & 1) != 0; }
s32 BattleVisual_RunUnitStateChangeSequence(u8 *battleContext, StateChangeSequenceYieldContextView *yieldContext, s32 unit, s32 indicatorValue, s32 operationOutcomeFlags, u16 animationId, s32 p6, s32 unitFlagAdditionBits, s32 unitFlagRemovalBits, s32 p9)
{
    u32 finalStateAnimationEnabled = 1;
    u32 hideEffectHandle, droppedItemId, r7;
    StateChangeSequenceEffectFlags stateChangeEffectFlags;
    u8 q[2];
    BattleVisual_EnsureDisplayRuntime(yieldContext);
    Unit_GetTilePosition(unit, &q[1], &q[0]);
    if (animationId != 0xff) UnitActor_QueueAnimationByUnit(unit, animationId, Unit_GetDirection(unit), 0, 0);
    if (p6 != 0) {
        UnitActor_QueueStateChangeSoundEffectByUnit(unit, 0x27, 0);
    } else {
        UnitActor_QueueStateChangeSoundEffectByUnit(unit, 0x12, 0);
    }
    for (;;) {
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, unit) != 0) break;
        yieldContext->yieldCallback(1);
    }
    r7 = 0;
    if (BattleVisual_ApplyUnitStateChangeEffects(battleContext, unit, unit, unitFlagAdditionBits, unitFlagRemovalBits, r7, operationOutcomeFlags, r7, animationId, 1, r7, &stateChangeEffectFlags) != 0) UnitActor_QueueAnimationWaitByUnit(unit);
    BattleVisual_QueueUnitValueIndicator(unit, indicatorValue, 0, p6);
    UnitActor_QueueAnimationWaitByUnit(unit);
    UnitActor_QueueStateAnimationWithFlagsClearedByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, unit, 1);
    for (;;) {
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, unit) != 0 && BattleVisual_IsActiveDisplayListEmptyOrAbsent() != 0) break;
        yieldContext->yieldCallback(1);
    }
    BattleVisual_ReleaseDisplayRuntime();
    for (;;) {
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, unit) != 0) break;
        yieldContext->yieldCallback(1);
    }
    if (Unit_TestStateFlagOne(unit) != 0 || Unit_TestFlagSafe(unit, 2) != 0) {
        droppedItemId = 0;
        if (Unit_TestFlagSafe(unit, 2) != 0) r7 = 1; else r7 = droppedItemId;
        if (p9 != 0 || Unit_CanTriggerEquipmentRecovery(unit) != 0) r7 |= 0x80;
        BattleVisual_BeginPresentationContext(battleContext, 0, yieldContext);
        hideEffectHandle = 0;
        if ((r7 & 0x7f) == 1) {
            void *requestedHideEffectHandle = Efx_RequestUnitHideSequenceResource();
            hideEffectHandle = (u32)requestedHideEffectHandle;
            Efx_WaitForHandleReadyOrAbsent(requestedHideEffectHandle, Battle_GetContext()->yieldContext);
            EfxPool_CreateInstanceFromHandle(requestedHideEffectHandle);
        }
        if (p9 != 0 || Unit_CanTriggerEquipmentRecovery(unit) != 0 || !c400(unit)) {
            BattleVisual_RunUnitHideOrEffectSequence(unit, (void *)hideEffectHandle, r7, Battle_GetContext()->yieldContext);
        }
        if (hideEffectHandle != 0) Efx_RequestHandleReleaseThunk((void *)hideEffectHandle);
        if (p9 != 0 || Unit_CanTriggerEquipmentRecovery(unit) != 0) {
            Battle_ExecuteAndPresentUnitAbility(unit, 0x3b, (u16)UnitType_FindAbilityEntryIndex(0x3b, 3), 3);
            if (Unit_CanTriggerEquipmentRecovery(unit) != 0) Unit_RecordEquipmentRecoveryUse(unit);
        } else {
            if (!c400(unit) && c1(unit) && Unit_TestFlagSafe(unit, 2) == 0) {
                droppedItemId = (u16)BattleCalc_CallFunction(battleContext + 0x6c + 0xc400, 4, 0x4007, gBattleUnitStateChangeDropQueryArgumentFormat, unit);
            }
            BattleCalc_Release((u8 *)Battle_GetContext() + 0x6c + 0xc400);
            if (droppedItemId != 0) BattleVisual_RequestItemIncrementAndShowDrop(droppedItemId, q[1], q[0], yieldContext);
            if (Unit_TestFlagSafe(unit, 2) == 0 && !c400(unit)) {
                Battle_BuildUnitOrder((u8 *)Battle_GetContext() + 0x380 + 0xc000, 0, 0x18, 0, &unit, 1, 0x32);
                if (MenuGraphics_GetUnitStripState() != 0) {
                    MenuGraphics_StartUnitStripUnitListTransition(&unit, 1, 1);
                    do {
                        Battle_GetContext()->yieldContext->yieldCallback(1);
                    } while (MenuGraphics_GetUnitStripState() != 1);
                }
                {
                    StateChangeSequenceBattleContextPrefixView *actorReleaseBattleContext = Battle_GetContext();
                    void *unitActor = UnitActor_FindByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, unit);
                    UnitActor_Release((u8 *)actorReleaseBattleContext + 0x1b8 + 0x9c00, unitActor);
                }
                Unit_FinalizeBattleRemoval(unit);
                finalStateAnimationEnabled = 0;
            }
        }
        BattleVisual_EndPresentationContext(battleContext, yieldContext, 0, 0, 0);
    } else {
        BattleCalc_Release((u8 *)Battle_GetContext() + 0x6c + 0xc400);
    }
    if (MenuGraphics_GetUnitStripState() != 0) MenuGraphics_ReloadCachedUnitResources();
    if (finalStateAnimationEnabled != 0) UnitActor_QueueStateAnimationByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, unit, 0);
    goto cond;
body:
    Battle_GetContext()->yieldContext->yieldCallback(1);
cond:
    if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, unit) == 0) goto body;
    MenuGraphics_ClearEligibleUnitStripExitMarks();
    return 1;
}
