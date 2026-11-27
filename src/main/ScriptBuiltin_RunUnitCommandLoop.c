#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off

extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 UnitType_FindAbilityEntryIndex(u32 a, u32 b);
extern u32 Unit_CalculateAbilityCost(u32 a, u32 b);
extern u8 *Battle_GetContext(void);
extern u32 Battle_SelectUnitCommand(u8 *a, s32 b, u32 c, void *d, void *e);
extern void Battle_SetUnitSelectionEnabled(s32 a);
extern void MapCursor_SetMode(s32 a);
extern u32 UnitActor_FindByUnit(void *a, u32 b);
extern void UnitActor_GetBattleSlotPosition(void *n, u8 *a, u8 *b);
extern u32 UnitActorManager_FindActorCoveringTile(void *a, u32 b, u32 c);
extern u32 UnitActor_GetUnit(void);
extern void SaveData_SetByteVariable(u32 a, u32 b);
extern s32 Obj_RunDismissibleMessagePrompt(u32 a, s32 b, u32 c);
extern void BattleVisual_RunUnitPairScriptSequence(u8 *self, u32 r9, u32 r8, u32 d, u32 e);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern void BattleCalc_Release(void *);
extern u32 Battle_RunAbilityTargetSelection(void *a, u8 *b, u32 c, u32 d, void *e, void *f, u32 g, u32 h);
extern void UiWindow_AdvanceCurrentTextRequest(void);
extern void MsgGroup_Unload(s32 a);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32);
extern s32 Unit_FindAdjacentGeneratedReplacementTarget(s32);
extern void func_02097f74(s32, u8 *, u8 *);
extern s32 Battle_HasUnitPlacementCapacity(s32 a);
extern void Unit_CommitPendingSaveFlag(void *a);
extern u32 Rand_NextU32(u32 a);
extern u32 BattleVisual_ReplaceUnitWithGeneratedUnit(u8 *o, u32 c, u32 r6, u32 r4);
extern void Battle_RefreshCurrentUnitOrderStrip(s32);
extern void Battle_RefreshCurrentUnitStripAndWait(s32 a);
extern void Battle_RequestFirstCachedOrderUnitPreviewAndWait(u32 a);
extern void Battle_EnableCursorHeightWindow(void);
extern void Battle_DisableCursorHeightWindow(void);
extern s32 Battle_UsesAutomaticUnitCommandInput(u32 a);
extern void Battle_LoadCommandMessageGroupAndWait(u32 p);
extern void UiWindow_SetAbilityTextRequest(s32 unused, s32 n, s32 flag);
extern void Mem_Free(void *a);
extern void Battle_CancelTileSearchRequest(void);
extern u8 *SaveData_GetSecondaryBlockThunk();
extern u32 Battle_SelectHighestPriorityCommandLoopUnit(void);
extern void Battle_ClearUnitAdjacencyTileFlags(void);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern s32 UnitActor_IsStatusIconFadeComplete(void);
extern void ScriptVm_PushArguments(void *, const char *, ...);
extern s32 ScriptVm_CallFunction(void *, u32, u32);
extern u32 Battle_CreateActionList(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern void ScriptVm_ClearGlobals(s32, s32);
extern void func_0208328c(s32);
extern void UnitActorManager_AdjustUnitOrderReadinessCost(u8 *p, s32 a);
extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32 a, s32 b, s32 c);
extern s32 Battle_ShouldDuplicateWeaponActionCommands(s32 a, s32 b, s32 c);
extern u32 BattleScript_CallCommandLoopHook(void *o, u32 id);
extern void Unit_SetFlag(u32 a, u32 b, u32 c);
extern void Battle_ResolveActionSequence(u32, void *, void *, s32, s32, s32, s32, s32);
extern void UnitActor_GetRenderPositionByUnit(u32 a, s16 *b);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, s32 c);
extern s32 Battle_GetCameraMoveState(void);
extern s32 MenuGraphics_GetSelectedUnit(void);
extern s32 MenuGraphics_PollUnitResourceSlotCleanup(u32 a);
extern void BattleVisual_PresentActionListAndUnitMessages(void *, u32, s32, s32);
extern void Battle_RunPostActionScriptAndEffects(void);
extern void UnitActorManager_QueueStateAnimationTransitions(void *, s32, s32);
extern s32 Unit_IsEligibleForCurrentOrderSelection(u32);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeIn(void);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern void Battle_ReleaseActionList(u32);
extern const char gScriptBuiltinRunUnitCommandLoopArgumentFormat[];
extern const char gBattleUnitCommandLoopEmptyArgumentFormat[];

typedef struct { u32 f0, f4; u8 b8; u8 p9[3]; u32 fc; } W;
typedef struct { u32 f0, f4, f8; u16 h0c, h0e; u32 lo : 6; u32 b6 : 1; } T;
typedef struct {
    u16 a0 : 1; u16 a1 : 1; u16 a2 : 1; u16 f3 : 5; u16 pb : 2;
    u16 a10 : 1; u16 a11 : 1; u16 pc : 1; u16 a13 : 1; u16 pd : 2;
} Fl;
typedef struct { u8 b0, b1; Fl fl; u32 p4, p8; W w; } En;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
typedef struct { u8 pad[0x1c]; s16 h30; u8 pb[2]; } Hh;

#define GM() (Battle_GetContext() + 0xc000)
#define F(T, off) (*(T *)(Battle_GetContext() + (off)))
#define WAIT(x) ((*(M **)(Battle_GetContext() + 0xc90c))->cb(x))
#define CAT2(a, b) a##b
#define CAT(a, b) CAT2(a, b)
#define WAITWHILE(cond) goto CAT(wc, __LINE__); CAT(wb, __LINE__): WAIT(r4); CAT(wc, __LINE__): if (cond) goto CAT(wb, __LINE__);

static inline s32 chk(u32 id)
{
    return (Unit_GetProperty(id, 8) & 0x20) != 0;
}
static inline s32 ge(u32 a, u32 b)
{
    return a >= b;
}

s32 ScriptBuiltin_RunUnitCommandLoop(u8 *self)
{
    u32 B;
    u32 A0;
    u8 r5;
    u32 st;
    s32 r6;
    s32 r7;
    u32 C;
    u32 fl20;
    u32 A;
    s32 r8;
    T t74;
    u8 b2d;
    s32 r9;
    En en[6];
    u32 v1c;
    s16 pos[2];
    u8 v18;
    u32 r4;
    u8 b2c;
    W w[2];
    T t40;
    u8 *p14;
    s32 r10;
    s32 r11;
    MI_CpuFill8(en, 0, 0xa8);
    ScriptVm_ReadArguments(self, gScriptBuiltinRunUnitCommandLoopArgumentFormat, &A, &B, &C);
    A0 = A;
    MI_CpuFill8(&t74, 0, 0x14);
    t74.b6 = 1;
    t74.lo = 0;
top:
    r6 = 0;
    r7 = r6;
    MI_CpuFill8(&w[0], r6, 0x10);
    r5 = r6;
    t74.h0c = Unit_GetProperty(A, 0x1f);
    t74.h0e = Unit_GetProperty(A, 0x1d);
    if (C == 0) {
        F(u32, 0xc930) &= ~0x40000000;
        *(u32 *)(self + 0x208) = Battle_SelectUnitCommand(Battle_GetContext(), A, B, &w[0], &t74);
    } else {
        w[0].f0 = 0x276;
        w[0].f4 = (u16)UnitType_FindAbilityEntryIndex(0x276, 0x82);
        F(u32, 0xc930) |= 0x40000000;
        en[0].fl.a1 = 1;
        en[0].fl.a11 = 1;
        r5 = 0xc;
        r6 = 1;
        *(u32 *)(self + 0x208) = 0x80000276;
    }
    if (*(u32 *)(self + 0x208) & 0x80000000) goto e78;
    Battle_SetUnitSelectionEnabled(0);
    if ((*(u32 *)(self + 0x208) & 0x8000000) == 0) goto fin;
    switch (*(u32 *)(self + 0x208) & 0xff) {
    case 1: case 2: case 3: case 4:
        MI_CpuFill8(&w[0], 0, 0x10);
        w[0].f4 = 0;
        w[0].f0 = 0x31f;
        r5 = *(u32 *)(self + 0x208) & 0xff;
        break;
    case 5:
        MI_CpuFill8(&w[0], 0, 0x10);
        w[0].f0 = 0x39;
        w[0].f4 = (u16)UnitType_FindAbilityEntryIndex(0x39, 3);
        r5 = *(u32 *)(self + 0x208);
        r5 &= 0xff;
        *(u32 *)(self + 0x208) = 0x80000000;
        break;
    case 6:
        MI_CpuFill8(&w[0], 0, 0x10);
        w[0].f0 = 0xc1;
        w[0].f4 = (u16)UnitType_FindAbilityEntryIndex(0xc1, 0x1d);
        r5 = *(u32 *)(self + 0x208);
        r5 &= 0xff;
        *(u32 *)(self + 0x208) = 0x80000000;
        break;
    case 7:
        MI_CpuFill8(&w[0], 0, 0x10);
        w[0].f0 = 0xd9;
        w[0].f4 = (u16)UnitType_FindAbilityEntryIndex(0xd9, 0x1b);
        r5 = *(u32 *)(self + 0x208);
        r5 &= 0xff;
        *(u32 *)(self + 0x208) = 0x80000000;
        break;
    case 8:
        MI_CpuFill8(&w[0], 0, 0x10);
        w[0].f0 = 0xf9;
        w[0].f4 = (u16)UnitType_FindAbilityEntryIndex(0xf9, 0x20);
        r5 = *(u32 *)(self + 0x208);
        r5 &= 0xff;
        *(u32 *)(self + 0x208) = 0x80000000;
        break;
    case 9:
        MI_CpuFill8(&w[0], 0, 0x10);
        w[0].f0 = 0xbc;
        w[0].f4 = (u16)UnitType_FindAbilityEntryIndex(0xbc, 0x14);
        r5 = *(u32 *)(self + 0x208);
        r5 &= 0xff;
        *(u32 *)(self + 0x208) = 0x80000000;
        break;
    case 10:
        MI_CpuFill8(&w[0], 0, 0x10);
        w[0].f0 = 0x3d;
        w[0].f4 = (u16)UnitType_FindAbilityEntryIndex(0x3d, 3);
        r5 = *(u32 *)(self + 0x208);
        r5 &= 0xff;
        *(u32 *)(self + 0x208) = 0x80000000;
        break;
    case 12:
        MapCursor_SetMode(0);
        MI_CpuFill8(&w[0], 0, 0x10);
        w[0].f0 = 0x70;
        w[0].f4 = (u16)UnitType_FindAbilityEntryIndex(0x70, 0xa);
        UnitActor_GetBattleSlotPosition((void *)UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, A), &en[0].b0, &en[0].b1);
        r5 = *(u32 *)(self + 0x208) & 0xff;
        F(u32, 0xc930) |= 0x20000000;
        en[0].fl.f3 = r5;
        en[0].fl.a1 = 1;
        *(u32 *)(self + 0x208) = 0x80000000;
        SaveData_SetByteVariable(0x173, 0);
        break;
    case 13:
        if (Obj_RunDismissibleMessagePrompt(0x90b3, -1, F(u32, 0xc90c)) != 0) goto top;
        BattleVisual_RunUnitPairScriptSequence(Battle_GetContext(), F(u32, 0xc90c), A, 0, 1);
        *(u32 *)(self + 0x208) = 0x80000000;
        return 2;
    case 14:
        BattleCalc_AcquireRuntime(Battle_GetContext() + 0x6c + 0xc400);
        r4 = 1;
        WAITWHILE(BattleCalc_IsRuntimeReady(Battle_GetContext() + 0x6c + 0xc400) == 0)
        MI_CpuFill8(&w[0], 0, 0x10);
        r4 = A;
        r4 = Battle_RunAbilityTargetSelection(&en[0], Battle_GetContext(), r4, 0, &w[0], &t74, 1, r4);
        UiWindow_AdvanceCurrentTextRequest();
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
        BattleCalc_Release(Battle_GetContext() + 0x6c + 0xc400);
        if (r4 == 0) goto top;
        {
            u8 *g5 = Battle_GetContext();
            r4 = (u32)Battle_GetContext();
            UnitActorManager_FindActorCoveringTile(Battle_GetContext() + 0x1b8 + 0x9c00, en[0].b0, en[0].b1);
            BattleVisual_RunUnitPairScriptSequence(g5, *(u32 *)((u8 *)r4 + 0xc90c), A, UnitActor_GetUnit(), 0);
        }
        *(u32 *)(self + 0x208) = 0x80000000;
        return 2;
    case 15:
        UnitActor_CopyDirectionAndPlacementToBattleSlot(A);
        r4 = Unit_FindAdjacentGeneratedReplacementTarget(A);
        func_02097f74(r4, &b2d, &b2c);
        if (Battle_HasUnitPlacementCapacity(-1) != 0) {
            u32 tick = Rand_NextU32(0);
            if (ge(b2d, tick % 99 + 1)) goto c15;
        }
        Unit_CommitPendingSaveFlag((void *)r4);
        return 2;
c15:
        *(u32 *)(self + 0x208) = 0x8000031f;
        w[0].f0 = 0x31f;
        w[0].f4 = 0;
        UnitActor_GetBattleSlotPosition((void *)UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, A), &en[0].b0, &en[0].b1);
        MapCursor_SetMode(0);
        r6 = (u32)Battle_GetContext();
        A = BattleVisual_ReplaceUnitWithGeneratedUnit((u8 *)r6, F(u32, 0xc90c), r4, A);
        F(u32, 0xc918) = A;
        Battle_RefreshCurrentUnitOrderStrip(1);
        Battle_RefreshCurrentUnitStripAndWait(F(u32, 0xc90c));
        Battle_RequestFirstCachedOrderUnitPreviewAndWait(F(u32, 0xc90c));
        r6 = 1;
        goto e78;
    default:
        return 2;
    }
e78:
    BattleCalc_AcquireRuntime(Battle_GetContext() + 0x6c + 0xc400);
    r8 = 0;
    r4 = 1;
    for (;;) {
        if (BattleCalc_IsRuntimeReady(Battle_GetContext() + 0x6c + 0xc400) != 0) break;
        WAIT(r4);
        r8++;
    }
    if (w[0].b8 != 0) F(u32, 0xc4ec) = w[0].fc;
    if (r6 != 0 || r5 == 0xc || chk(A)) {
        en[0].w = *(W *)&w[0];
        st = 1;
        en[0].fl.a0 = 0;
        goto l82c8;
    }
    Battle_EnableCursorHeightWindow();
    if (Battle_UsesAutomaticUnitCommandInput(A) != 0) Battle_LoadCommandMessageGroupAndWait(F(u32, 0xc90c));
    for (;;) {
        fl20 = 0;
        r6 = (u32)&en[r7];
        MI_CpuFill8((void *)r6, 0, 0x1c);
        if (Battle_UsesAutomaticUnitCommandInput(A) != 0) {
            u32 ty = ((u8 (*)[16])((u8 *)w + 8))[r7][0];
            if (ty == 9) UiWindow_SetAbilityTextRequest(0, 0x139, 1);
            else if (ty == 2) UiWindow_SetAbilityTextRequest(0, 0x95, 1);
            else UiWindow_SetAbilityTextRequest(0, w[r7].f0, 1);
        }
        r4 = A;
        st = Battle_RunAbilityTargetSelection((void *)r6, Battle_GetContext(), r4, r5, &w[r7], &t74, 0, r4);
        if (r5 == 0) {
            ((En *)r6)->fl.a0 = 1;
        } else if (r5 == 4) {
            En *e4 = &en[r7];
            e4->fl.a0 = 0;
            r7++;
            en[r7] = *e4;
            en[r7].fl.a0 = 0;
            en[0].fl.a2 = 1;
        }
        if (r7 == 0 && st != 0 && ((u8 (*)[16])((u8 *)w + 8))[r7][0] == 9) {
            r7++;
            r8 = (u32)&en[r7];
            MI_CpuFill8((void *)r8, 0, 0x1c);
            p14 = (u8 *)&w[r7];
            MI_CpuFill8(p14, 0, 0x10);
            t40 = t74;
            r6 = (r7 - 1) * 0x1c;
            t40.lo = 6;
            r4 = Unit_GetProperty(A, 0x1f);
            {
                s32 d = r4 - Unit_CalculateAbilityCost(A, (u16)*(u32 *)((u8 *)en + 0xc + r6));
                if (d < 0) d = 0;
                t40.h0c = d;
            }
            r4 = Unit_GetProperty(A, 0x1d);
            {
                s32 d = r4 - Unit_CalculateAbilityCost(A, (u16)*(u32 *)((u8 *)en + 0xc + r6));
                if (d < 0) d = 0;
                t40.h0e = d;
            }
            r4 = r7 * 0x1c;
            goto l18c;
l18c:
            r6 = 0;
            if (Battle_SelectUnitCommand(Battle_GetContext(), A, B, p14, &t40) == 0x20000000) {
                fl20 = 1;
                r7--;
                goto f230;
            }
            MI_CpuFill8((u8 *)en + r4, r6, 0x1c);
            r9 = A;
            {
                u32 ok;
                ok = Battle_RunAbilityTargetSelection((u8 *)en + r4, Battle_GetContext(), r9, r5, &w[r7], &t74, 0, r9);
                if (r5 == 0) ((En *)r8)->fl.a0 = 1;
                if (ok == 0) r6 = 1;
            }
            if (r6 != 0) goto l18c;
        }
f230:
        if (fl20 == 0) break;
    }
    if (st != 0) {
        UiWindow_SetAbilityTextRequest(0, 0, 1);
        UiWindow_AdvanceCurrentTextRequest();
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
    } else {
        UnitActor_GetRenderPositionByUnit(A0, pos);
        Battle_StartFourPointCameraMove(pos[0] - 0x80, pos[1] - 0x78, 0x10);
        r4 = 1;
        WAITWHILE(Battle_GetCameraMoveState() != 0)
    }
l82c8:
    Battle_DisableCursorHeightWindow();
    if (st != 0) {
        r6 = 0;
        BattleCalc_Release(Battle_GetContext() + 0x6c + 0xc400);
        r4 = 1;
        goto wcond;
wbody:
        if (r6 > 0x1000) goto wend;
        WAIT(r4);
        r6++;
wcond:
        if (MenuGraphics_PollUnitResourceSlotCleanup(MenuGraphics_GetSelectedUnit()) == 0) goto wbody;
wend:
        BattleCalc_AcquireRuntime(Battle_GetContext() + 0x6c + 0xc400);
        r4 = 1;
        WAITWHILE(BattleCalc_IsRuntimeReady(Battle_GetContext() + 0x6c + 0xc400) == 0)
        if (!chk(A)) {
            Hh *h = (Hh *)UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, A);
            UnitActor_CopyDirectionAndPlacementToBattleSlot(A);
            UnitActor_CopyDirectionAndPlacementToBattleSlot(A0);
            if (h != 0 && *(u32 *)((u8 *)h + 0xc0) != 0) {
                Battle_CancelTileSearchRequest();
                Mem_Free((void *)*(u32 *)((u8 *)h + 0xc0));
                *(u32 *)((u8 *)h + 0xc0) = 0;
            }
            UnitActor_CopyDirectionAndPlacementToBattleSlot(A);
            v1c = (u8)(*(s16 *)((u8 *)h + 0x30) / 32);
            v18 = (u8)(*(s16 *)((u8 *)h + 0x34) / 32);
        }
        r7++;
        if (r5 == 0) {
            r4 = *(u16 *)(SaveData_GetSecondaryBlockThunk() + 0x14cc);
            *(u16 *)(SaveData_GetSecondaryBlockThunk() + 0x14ce) = r4;
            {
                u32 ty = (u8)en[0].w.b8;
                if (ty == 5 || ty == 9) *(u16 *)(SaveData_GetSecondaryBlockThunk() + 0x14cc) = 0x139;
                else if (ty == 2) *(u16 *)(SaveData_GetSecondaryBlockThunk() + 0x14cc) = 0x95;
                else {
                    r4 = en[0].w.f0;
                    *(u16 *)(SaveData_GetSecondaryBlockThunk() + 0x14cc) = r4;
                }
            }
        }
        if (r5 == 0xc) Battle_ClearUnitAdjacencyTileFlags();
        UnitActor_RequestStatusIconFadeOut();
        WAIT(1);
        Battle_RequestFirstCachedOrderUnitPreviewAndWait(F(u32, 0xc90c));
        r4 = 1;
        WAITWHILE(UnitActor_IsStatusIconFadeComplete() == 0)
        ScriptVm_PushArguments((void *)F(u32, 0xc910), gBattleUnitCommandLoopEmptyArgumentFormat);
        ScriptVm_CallFunction((void *)F(u32, 0xc910), 2, 1);
        r4 = (u32)Battle_GetContext();
        *(u32 *)((u8 *)r4 + 0xc91c) = Battle_CreateActionList();
        MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
        ScriptVm_ClearGlobals(F(s32, 0xc4a4), 0x10);
        func_0208328c(1);
        UnitActorManager_AdjustUnitOrderReadinessCost(Battle_GetContext() + 0x1b8 + 0x9c00, 0x14);
        if (r5 == 0) {
            if (Battle_HasWeaponAttackAreaExpansion(A, (u16)en[0].w.f0, Unit_GetNthWeapon(A, 0)) != 0 ||
                Battle_ShouldDuplicateWeaponActionCommands(A, (u16)en[0].w.f0, Unit_GetNthWeapon(A, 0)) != 0)
                en[0].fl.a2 = 1;
            if (Battle_ShouldDuplicateWeaponActionCommands(A, (u16)en[0].w.f0, Unit_GetNthWeapon(A, 0)) != 0) {
                r11 = 0;
                goto cp1c;
cp1b:
                r10 = (u32)&en[r11];
                r8 = (u32)&en[r7 + r11];
                *(En *)r8 = *(En *)r10;
                r11++;
                ((En *)r8)->fl.a2 = 1;
                ((En *)r10)->fl.a2 = 1;
cp1c:
                if (r11 < r7) goto cp1b;
                r7 = r7 << 1;
                r11 = 1;
                goto cp2c;
cp2b:
                en[r11].fl.a10 = 1;
                r11++;
cp2c:
                if (r11 < r7) goto cp2b;
            }
        }
        if (chk(A)) {
            Hh *h;
            A = Battle_SelectHighestPriorityCommandLoopUnit();
            h = (Hh *)UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, A);
            v1c = (u8)(*(s16 *)((u8 *)h + 0x30) / 32);
            v18 = (u8)(*(s16 *)((u8 *)h + 0x34) / 32);
            en[0].b0 = v1c;
            en[0].b1 = v18;
            en[0].fl.f3 = (u8)r5;
        }
        if (r5 != 0 && r5 < 0xc) {
            if (BattleScript_CallCommandLoopHook(Battle_GetContext() + 0x94 + 0xc400, A) != 0) F(u32, 0xc930) |= 8;
        }
        if (r5 != 0) en[0].fl.a13 = 1;
        if (w[0].b8 != 0) F(u32, 0xc4ec) = w[0].fc;
        r4 = (u32)Battle_GetContext();
        Battle_ResolveActionSequence(*(u32 *)((u8 *)r4 + 0xc91c), Battle_GetContext(), en, r7, A, v1c, v18, 0);
        if (!chk(A0) && r5 == 0) {
            if ((u16)en[0].w.f0 == 0x31f) {
                Unit_SetFlag(A, 0x31, 0);
                Unit_SetFlag(A, 0x32, 0);
                Unit_SetFlag(A, 0x33, 0);
                Unit_SetFlag(A, 0x34, 0);
            }
        }
        r11 = 0;
        goto fc;
fb:
        if (((u8 (*)[16])((u8 *)w + 8))[r11][0] == 0xa) {
            *(u32 *)(*(u8 **)(Battle_GetContext() + 0xc91c) + 0x10) = A0;
            goto fe;
        }
        r11++;
fc:
        if (r11 < r7) goto fb;
fe:
        WAIT(1);
        func_0208328c(0);
    }
    BattleCalc_Release(Battle_GetContext() + 0x6c + 0xc400);
    if (st == 0) goto top;
    r4 = (u32)Battle_GetContext();
    BattleVisual_PresentActionListAndUnitMessages((void *)r4, F(u32, 0xc91c), 0, 1);
    Battle_RunPostActionScriptAndEffects();
    UnitActorManager_QueueStateAnimationTransitions(Battle_GetContext() + 0x1b8 + 0x9c00, 0, 0);
    if (Unit_IsEligibleForCurrentOrderSelection(A0) == 0) {
        F(u32, 0xc918) = 0;
    } else if (A0 != A) {
        F(u32, 0xc918) = A0;
        Battle_RefreshCurrentUnitOrderStrip(0);
        Battle_RefreshCurrentUnitStripAndWait(F(u32, 0xc90c));
        Battle_RequestFirstCachedOrderUnitPreviewAndWait(F(u32, 0xc90c));
    }
    UnitActor_RequestStatusIconSelectionRebuild();
    UnitActor_RequestStatusIconFadeIn();
    UnitActorManager_QueueStateAnimationTransitions(Battle_GetContext() + 0x1b8 + 0x9c00, 0, 0);
    r5 = 1;
    r4 = r5;
    for (;;) {
        u8 *g = Battle_GetContext();
        s32 ret;
        if (g == 0) ret = r5; else ret = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
        if (ret != 0) break;
        WAIT(r4);
    }
fin:
    if (F(u32, 0xc91c) != 0) Battle_ReleaseActionList(F(u32, 0xc91c));
    F(u32, 0xc91c) = 0;
    F(u32, 0xc930) &= ~0x60000000;
    return 2;
}
