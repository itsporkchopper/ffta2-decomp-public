#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } UnitActionCommandTaskYieldView;
typedef struct {
    u8 targetTileX;
    u8 targetTileY;
    u16 f0 : 1;
    u16 pad : 12;
    u16 f13 : 1;
    u16 f14 : 1;
    u16 f15 : 1;
    u32 w4;
    u32 w8;
    u32 abilityId;
    u32 abilityArgument;
    u32 w14;
    u32 w18;
} ScriptUnitActionDescriptorView;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinRunUnitActionCommandArgumentFormat[];
extern const char gBattleUnitActionDirectValueQueryArgumentFormat[];
extern const char gBattleUnitActionNegatedValueQueryArgumentFormat[];
extern const char gBattleUnitActionApplyValueArgumentFormat[];
extern void BattleCalc_AcquireRuntime(s32);
extern s32 BattleCalc_IsRuntimeReady(s32);
extern void BattleCalc_Release(s32);
extern void Sound_PlayBattleEffect(s32);
extern s32 Unit_GetDirection(s32);
extern void UnitActor_QueueAnimationByUnit(s32, s32, s32, s32, s32);
extern void UnitActor_QueueAnimationWaitByUnit(s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, s32);
extern void Unit_SetFlag(s32, s32, s32);
extern s32 Unit_GetProperty(s32, s32);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_ReloadCachedUnitResources(void);
extern void UnitActor_QueueStateAnimationByUnit(s32, s32, s32);
extern s32 Unit_GetNthWeapon(s32, s32);
extern s32 Unit_TestStateFlagOne(s32);
extern s32 Unit_GetFirstBattleRelationPartner(s32);
extern s32 Unit_TestFlag(s32, s32);
extern s32 Battle_GetAbilityTargetResultClass(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Battle_CreateActionList(void);
extern void Battle_SetUnitActionOrTransitionFlag(s32);
extern void Battle_ResolveActionSequence(s32, s32, void *, s32, s32, s32, s32, s32);
extern void Map_CalculateTilePairViewOffset(s16 *, s32, s32, s32, u8);
extern void Battle_StartFourPointCameraMove(s32, s32, s32);
extern s32 Battle_GetCameraMoveState(void);
extern void BattleVisual_PresentActionListAndUnitMessages(s32, s32, s32, s32);
extern void Battle_RunPostActionScriptAndEffects(void);
extern void BattleSlot_UpdateDerivedProperties(void);
extern void Battle_ReleaseCurrentActionList(void);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeIn(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern s32 Unit_IsFlagFiveSet(s32);
extern s32 BattleCalc_CallFunction();
extern s32 Unit_GetDisplacementAnimationId(s32);
extern s32 abs(s32);
extern void BattleVisual_RunUnitStateChangeSequence(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
extern s32 UnitType_FindAbilityEntryIndex(s32, s32);
extern void Battle_ExecuteAndPresentUnitAbility(s32, s32, s32, s32);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
extern void UnitActorManager_QueueStateAnimationTransitions(s32, s32, s32);

#define WAIT_ON(cond) \
    goto c##__LINE__; \
    b##__LINE__: \
    (*(UnitActionCommandTaskYieldView **)(Battle_GetContext() + 0xc90c))->f0c(1); \
    c##__LINE__: \
    if (cond) goto b##__LINE__;

s32 ScriptBuiltin_RunUnitActionCommand(void *self, u32 functionId)
{
    s32 unit, commandId;
    s32 done;
    s32 facingDirection;
    ScriptVm_ReadArguments(self, gScriptBuiltinRunUnitActionCommandArgumentFormat, &unit, &commandId);
    done = 0;
    BattleCalc_AcquireRuntime(Battle_GetContext() + 0x6c + 0xc400);
    for (;;) {
        if (BattleCalc_IsRuntimeReady(Battle_GetContext() + 0x6c + 0xc400) != 0) break;
        (*(UnitActionCommandTaskYieldView **)(Battle_GetContext() + 0xc90c))->f0c(1);
    }
    if (commandId > 12) goto A;
    if (commandId >= 12) goto L6;
    if (commandId > 6) goto Lend;
    if (commandId < 2) goto Lend;
    switch (commandId) {
    case 2: goto L2;
    case 6: goto L6;
    }
    goto Lend;
A:
    if (commandId > 0x15) goto B;
    switch (commandId) {
    case 0x15: goto L15;
    }
    goto Lend;
B:
    switch (commandId) {
    case 0x35: goto L35;
    }
    goto Lend;
    {
    L2: {
        BattleCalc_Release(Battle_GetContext() + 0x6c + 0xc400);
        Sound_PlayBattleEffect(0x2a);
        facingDirection = Unit_GetDirection(unit);
        UnitActor_QueueAnimationByUnit(unit, 0x27, facingDirection, 0, 0);
        UnitActor_QueueAnimationWaitByUnit(unit);
        goto c1;
    b1:
        (*(UnitActionCommandTaskYieldView **)(Battle_GetContext() + 0xc90c))->f0c(1);
    c1:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit) == 0) goto b1;
        Unit_SetFlag(unit, 2, 0);
        *(s16 *)(unit + 0x34) = Unit_GetProperty(unit, 0x1e);
        if (MenuGraphics_GetUnitStripState() != 0) {
            MenuGraphics_ReloadCachedUnitResources();
        }
        UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit, 0);
        goto c2;
    b2:
        (*(UnitActionCommandTaskYieldView **)(Battle_GetContext() + 0xc90c))->f0c(1);
    c2:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit) == 0) goto b2;
        goto Lend;
    }
    L35: {
        s32 r5, r4;
        ScriptUnitActionDescriptorView actionDescriptor;
        s16 cameraViewOffset[4];
        if (unit == 0) goto Lend;
        if (Unit_GetNthWeapon(unit, 0) == 0) goto Lend;
        if (Unit_TestStateFlagOne(unit) != 0) goto Lend;
        if (Unit_GetFirstBattleRelationPartner(unit) == 0) goto Lend;
        r5 = Unit_GetFirstBattleRelationPartner(unit);
        r4 = Unit_TestFlag(unit, 0x33);
        if (Battle_GetAbilityTargetResultClass(Battle_GetContext(), 0x31f, unit, r5) == 0) goto Lend;
        MI_CpuFill8(&actionDescriptor, 0, 0x1c);
        UnitActor_RequestStatusIconFadeOut();
        actionDescriptor.f0 = 0;
        actionDescriptor.targetTileX = Unit_GetBattleSlotProperty(r5, 0x2e);
        actionDescriptor.targetTileY = Unit_GetBattleSlotProperty(r5, 0x2f);
        actionDescriptor.abilityArgument = 0;
        actionDescriptor.abilityId = 0x31f;
        actionDescriptor.f14 = 1;
        r5 = Battle_GetContext();
        *(s32 *)(r5 + 0xc91c) = Battle_CreateActionList();
        Battle_SetUnitActionOrTransitionFlag(1);
        actionDescriptor.f13 = 1;
        Unit_SetFlag(unit, 0x33, 0);
        {
            s32 actionListContext = Battle_GetContext();
            s32 resolutionContext = Battle_GetContext();
            s32 sourceTileX = Unit_GetBattleSlotProperty(unit, 0x2e);
            s32 sourceTileY = Unit_GetBattleSlotProperty(unit, 0x2f);
            Battle_ResolveActionSequence(*(s32 *)(actionListContext + 0xc91c), resolutionContext, &actionDescriptor, 1, unit, (u8)sourceTileX, (u8)sourceTileY, 0);
        }
        Unit_SetFlag(unit, 0x33, r4);
        (*(UnitActionCommandTaskYieldView **)(Battle_GetContext() + 0xc90c))->f0c(1);
        Battle_SetUnitActionOrTransitionFlag(0);
        BattleCalc_Release(Battle_GetContext() + 0x6c + 0xc400);
        {
            s32 cameraSourceTileX = Unit_GetBattleSlotProperty(unit, 0x2e);
            s32 cameraSourceTileY = Unit_GetBattleSlotProperty(unit, 0x2f);
            Map_CalculateTilePairViewOffset(cameraViewOffset, (u8)cameraSourceTileX, (u8)cameraSourceTileY, actionDescriptor.targetTileX, actionDescriptor.targetTileY);
        }
        Battle_StartFourPointCameraMove(cameraViewOffset[0], cameraViewOffset[1], 0x10);
        goto c3;
    b3:
        (*(UnitActionCommandTaskYieldView **)(Battle_GetContext() + 0xc90c))->f0c(1);
    c3:
        if (Battle_GetCameraMoveState() != 0) goto b3;
        r4 = Battle_GetContext();
        BattleVisual_PresentActionListAndUnitMessages(r4, *(s32 *)(Battle_GetContext() + 0xc91c), 0, 0);
        Battle_RunPostActionScriptAndEffects();
        Unit_GetProperty(unit, 1);
        BattleSlot_UpdateDerivedProperties();
        Battle_ReleaseCurrentActionList();
        UnitActor_RequestStatusIconSelectionRebuild();
        UnitActor_RequestStatusIconFadeIn();
        done = 1;
        goto Lend;
    }
    L6: {
        s32 effectValue, operationOutcomeFlags, r9, stateAnimationId, absoluteEffectValue, presentationContext, taskPointerContext, flagScratchContext;
        MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
        UnitActor_RequestStatusIconFadeOut();
        done = Unit_IsFlagFiveSet(unit);
        if (commandId == 0xc) {
            effectValue = BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 4, 0x4002, gBattleUnitActionDirectValueQueryArgumentFormat, unit);
            r9 = 0;
            if (effectValue < 0) r9 = 1;
        } else {
            effectValue = BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 4, 0x4003, gBattleUnitActionNegatedValueQueryArgumentFormat, unit);
            effectValue = -effectValue;
            r9 = 1;
            if (effectValue > 0) r9 = 0;
        }
        if (r9 != 0) {
            stateAnimationId = 0x18;
        } else {
            stateAnimationId = Unit_GetDisplacementAnimationId(unit);
        }
        MI_CpuFill8((void *)(Battle_GetContext() + 0x4c0 + 0xc000), 0, 0xc);
        MI_CpuFill8((void *)(Battle_GetContext() + 0xb4 + 0xc400), 0, 0xc);
        operationOutcomeFlags = BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 0, 0x4002, gBattleUnitActionApplyValueArgumentFormat, unit, effectValue, 0);
        presentationContext = Battle_GetContext();
        taskPointerContext = Battle_GetContext();
        absoluteEffectValue = abs(effectValue);
        flagScratchContext = Battle_GetContext();
        BattleVisual_RunUnitStateChangeSequence(presentationContext, *(s32 *)(taskPointerContext + 0xc90c), unit, absoluteEffectValue, operationOutcomeFlags, stateAnimationId, r9,
                      flagScratchContext + 0x4c0 + 0xc000, Battle_GetContext() + 0xb4 + 0xc400, done);
        UnitActor_RequestStatusIconSelectionRebuild();
        UnitActor_RequestStatusIconFadeIn();
        MenuGraphics_EnableUnitAnimationAdvance();
        goto Lend;
    }
    L15:
        Battle_ExecuteAndPresentUnitAbility(unit, 0xe5, (u16)UnitType_FindAbilityEntryIndex(0x3b, 0x1d), 4);
        done = 1;
        goto Lend;
    }
    Lend:
    if (done != 0) {
        UnitActorManager_QueueStateAnimationTransitions(Battle_GetContext() + 0x1b8 + 0x9c00, 0, 0);
        for (;;) {
            s32 allActorQueuesEmpty;
            if (Battle_GetContext() == 0) {
                allActorQueuesEmpty = 1;
            } else {
                allActorQueuesEmpty = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
            }
            if (allActorQueuesEmpty != 0) break;
            (*(UnitActionCommandTaskYieldView **)(Battle_GetContext() + 0xc90c))->f0c(1);
        }
    }
    return 2;
}
