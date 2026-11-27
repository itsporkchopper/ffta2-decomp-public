#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct {
    u8 a;
    u8 b;
    u16 f0 : 1;
    u16 pad : 12;
    u16 f13 : 1;
    u16 f14 : 1;
    u16 f15 : 1;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u32 w14;
    u32 w18;
} St;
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
extern s32 func_020621f8(s32);
extern s32 Unit_GetFirstBattleRelationPartner(s32);
extern s32 Unit_TestFlag(s32, s32);
extern s32 Battle_GetAbilityTargetResultClass(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Battle_CreateActionList(void);
extern void func_0208328c(s32);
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
    (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1); \
    c##__LINE__: \
    if (cond) goto b##__LINE__;

s32 ScriptBuiltin_RunUnitActionCommand(void *self)
{
    s32 a, cmd;
    s32 done;
    s32 tmp;
    ScriptVm_ReadArguments(self, gScriptBuiltinRunUnitActionCommandArgumentFormat, &a, &cmd);
    done = 0;
    BattleCalc_AcquireRuntime(Battle_GetContext() + 0x6c + 0xc400);
    for (;;) {
        if (BattleCalc_IsRuntimeReady(Battle_GetContext() + 0x6c + 0xc400) != 0) break;
        (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
    }
    if (cmd > 12) goto A;
    if (cmd >= 12) goto L6;
    if (cmd > 6) goto Lend;
    if (cmd < 2) goto Lend;
    switch (cmd) {
    case 2: goto L2;
    case 6: goto L6;
    }
    goto Lend;
A:
    if (cmd > 0x15) goto B;
    switch (cmd) {
    case 0x15: goto L15;
    }
    goto Lend;
B:
    switch (cmd) {
    case 0x35: goto L35;
    }
    goto Lend;
    {
    L2: {
        BattleCalc_Release(Battle_GetContext() + 0x6c + 0xc400);
        Sound_PlayBattleEffect(0x2a);
        tmp = Unit_GetDirection(a);
        UnitActor_QueueAnimationByUnit(a, 0x27, tmp, 0, 0);
        UnitActor_QueueAnimationWaitByUnit(a);
        goto c1;
    b1:
        (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
    c1:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) goto b1;
        Unit_SetFlag(a, 2, 0);
        *(s16 *)(a + 0x34) = Unit_GetProperty(a, 0x1e);
        if (MenuGraphics_GetUnitStripState() != 0) {
            MenuGraphics_ReloadCachedUnitResources();
        }
        UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a, 0);
        goto c2;
    b2:
        (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
    c2:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) goto b2;
        goto Lend;
    }
    L35: {
        s32 r5, r4;
        St st;
        s16 pos[4];
        if (a == 0) goto Lend;
        if (Unit_GetNthWeapon(a, 0) == 0) goto Lend;
        if (func_020621f8(a) != 0) goto Lend;
        if (Unit_GetFirstBattleRelationPartner(a) == 0) goto Lend;
        r5 = Unit_GetFirstBattleRelationPartner(a);
        r4 = Unit_TestFlag(a, 0x33);
        if (Battle_GetAbilityTargetResultClass(Battle_GetContext(), 0x31f, a, r5) == 0) goto Lend;
        MI_CpuFill8(&st, 0, 0x1c);
        UnitActor_RequestStatusIconFadeOut();
        st.f0 = 0;
        st.a = Unit_GetBattleSlotProperty(r5, 0x2e);
        st.b = Unit_GetBattleSlotProperty(r5, 0x2f);
        st.w10 = 0;
        st.wc = 0x31f;
        st.f14 = 1;
        r5 = Battle_GetContext();
        *(s32 *)(r5 + 0xc91c) = Battle_CreateActionList();
        func_0208328c(1);
        st.f13 = 1;
        Unit_SetFlag(a, 0x33, 0);
        {
            s32 b1 = Battle_GetContext();
            s32 b2 = Battle_GetContext();
            s32 x = Unit_GetBattleSlotProperty(a, 0x2e);
            s32 y = Unit_GetBattleSlotProperty(a, 0x2f);
            Battle_ResolveActionSequence(*(s32 *)(b1 + 0xc91c), b2, &st, 1, a, (u8)x, (u8)y, 0);
        }
        Unit_SetFlag(a, 0x33, r4);
        (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
        func_0208328c(0);
        BattleCalc_Release(Battle_GetContext() + 0x6c + 0xc400);
        {
            s32 x = Unit_GetBattleSlotProperty(a, 0x2e);
            s32 y = Unit_GetBattleSlotProperty(a, 0x2f);
            Map_CalculateTilePairViewOffset(pos, (u8)x, (u8)y, st.a, st.b);
        }
        Battle_StartFourPointCameraMove(pos[0], pos[1], 0x10);
        goto c3;
    b3:
        (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
    c3:
        if (Battle_GetCameraMoveState() != 0) goto b3;
        r4 = Battle_GetContext();
        BattleVisual_PresentActionListAndUnitMessages(r4, *(s32 *)(Battle_GetContext() + 0xc91c), 0, 0);
        Battle_RunPostActionScriptAndEffects();
        Unit_GetProperty(a, 1);
        BattleSlot_UpdateDerivedProperties();
        Battle_ReleaseCurrentActionList();
        UnitActor_RequestStatusIconSelectionRebuild();
        UnitActor_RequestStatusIconFadeIn();
        done = 1;
        goto Lend;
    }
    L6: {
        s32 r4, r7, r9, r10, r11, q6, q5, q4;
        MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
        UnitActor_RequestStatusIconFadeOut();
        done = Unit_IsFlagFiveSet(a);
        if (cmd == 0xc) {
            r4 = BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 4, 0x4002, gBattleUnitActionDirectValueQueryArgumentFormat, a);
            r9 = 0;
            if (r4 < 0) r9 = 1;
        } else {
            r4 = BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 4, 0x4003, gBattleUnitActionNegatedValueQueryArgumentFormat, a);
            r4 = -r4;
            r9 = 1;
            if (r4 > 0) r9 = 0;
        }
        if (r9 != 0) {
            r10 = 0x18;
        } else {
            r10 = Unit_GetDisplacementAnimationId(a);
        }
        MI_CpuFill8((void *)(Battle_GetContext() + 0x4c0 + 0xc000), 0, 0xc);
        MI_CpuFill8((void *)(Battle_GetContext() + 0xb4 + 0xc400), 0, 0xc);
        r7 = BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 0, 0x4002, gBattleUnitActionApplyValueArgumentFormat, a, r4, 0);
        q6 = Battle_GetContext();
        q5 = Battle_GetContext();
        r11 = abs(r4);
        q4 = Battle_GetContext();
        BattleVisual_RunUnitStateChangeSequence(q6, *(s32 *)(q5 + 0xc90c), a, r11, r7, r10, r9,
                      q4 + 0x4c0 + 0xc000, Battle_GetContext() + 0xb4 + 0xc400, done);
        UnitActor_RequestStatusIconSelectionRebuild();
        UnitActor_RequestStatusIconFadeIn();
        MenuGraphics_EnableUnitAnimationAdvance();
        goto Lend;
    }
    L15:
        Battle_ExecuteAndPresentUnitAbility(a, 0xe5, (u16)UnitType_FindAbilityEntryIndex(0x3b, 0x1d), 4);
        done = 1;
        goto Lend;
    }
    Lend:
    if (done != 0) {
        UnitActorManager_QueueStateAnimationTransitions(Battle_GetContext() + 0x1b8 + 0x9c00, 0, 0);
        for (;;) {
            s32 r;
            if (Battle_GetContext() == 0) {
                r = 1;
            } else {
                r = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
            }
            if (r != 0) break;
            (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
        }
    }
    return 2;
}
