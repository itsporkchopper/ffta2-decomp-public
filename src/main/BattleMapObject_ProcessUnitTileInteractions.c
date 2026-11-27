#include "types.h"
typedef struct { u32 f0, f4, f8; void (*fc)(u32); } DD;
typedef struct { u32 h, q, x, y; u16 s10, s12; u8 b14, b15; u8 pad16[2]; u8 f18[12]; u8 f24[12]; } E;
typedef struct { u32 f0; } L;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern u32 BattleMapObject_FindFirstEntryAtTile(u32, u32, u32);
extern u32 BattleMapObject_FindNextEntryAtTile(u32, u32, u32);
extern s32 BattleMapObject_PassesUnitInteractionFilter(u32);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern u8 *Battle_GetContext(void);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern u32 Unit_IsFlagFiveSet(u32);
extern u32 Unit_GetDisplacementAnimationId(u32);
extern u32 BattleMapObject_GetTileData(u32);
extern u32 BattleCalc_CallFunction(void *, s32, u32, const void *, ...);
extern void MI_CpuCopy8(void *, void *, u32);
extern u32 Unit_GetStateAnimationId(u32);
extern void BattleMapObject_RunTileInteractionEffect(E *, u32, u32, DD *);
extern void *BattleMapObject_UnlinkEntry(u32, u32);
extern void BattleMapObject_TryClearTileData(void *);
extern void BattleMapObject_ReindexGroupEntries(u32);
extern s32 Unit_TestFlagSafe(u32, u32);
extern s32 func_020621f8(u32);
extern s32 func_02063524(u32);
extern void BattleCalc_Release(void *);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32);
extern void Obj_RunDismissibleMessagePrompt(u32, s32, DD *);
extern void BattleVisual_BeginPresentationContext(u8 *, u32, DD *);
extern s32 BattleMapObject_RunUnitHideAndItemDrops(E *, s32, s32, DD *, u32 *);
extern u32 UnitType_FindAbilityEntryIndex(u32, u32);
extern void Battle_CreateAndResolveUnitAbilityActionList(u32, u32, u32, u32);
extern void BattleVisual_RunActionListPresentations(u8 *, u32);
extern void Battle_ReleaseActionList(u32);
extern void func_02063574(u32);
extern void BattleVisual_RunMessageAndUnitSummaryList(u32, DD *);
extern u32 List_Remove(u32, u32);
extern void Mem_Free(u32);
extern void BattleVisual_EndPresentationContext(u8 *, DD *, s32, s32, s32);
extern void ScriptVm_PushArguments(u32, const void *, ...);
extern void ScriptVm_CallFunction(u32, u32, u32);
extern void UnitActor_QueueStateAnimationByUnit(u8 *, u32, u32);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeIn(void);
extern void *gBattleMapObjectTileInteractionQueryArgumentFormat;
extern void *gBattleMapObjectTileInteractionProgramZeroArgumentFormat;
extern void *gBattleMapObjectPostInteractionEmptyArgumentFormat;
static inline s32 z6(u32 p) { return Unit_GetProperty(p, 6) == 0; }
static inline s32 f20(u32 p) { return (Unit_GetProperty(p, 8) & 0x20) != 0; }
#define G(o) (*(u32 *)(Battle_GetContext() + 0xc000 + (o)))
#define SYS (Battle_GetContext() + 0x6c + 0xc400)
#define SYS2 (Battle_GetContext() + 0x1b8 + 0x9c00)
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 BattleMapObject_ProcessUnitTileInteractions(u32 A, u32 B, u8 C, u8 D, DD *d)
{
    E w[8];
    u32 arr[12];
    u32 head;
    u32 y;
    u32 nxt;
    s32 f3c;
    s32 f38;
    u32 q;
    u32 h;
    s32 f34;
    s32 f30;
    s32 j;
    u32 u1;
    u32 u2;
    s32 n;
    s32 cnt;
    s32 i;
    s32 fl;
    u32 x;
    MI_CpuFill8(&head, 0, 4);
    MI_CpuFill8(w, 0, 0x180);
    f34 = 0;
    f3c = 0;
    cnt = 0;
    if (B != 0) {
        ((volatile u32 *)arr)[0] = B;
        n = 1;
        goto afterfill;
    }
    n = 0;
    i = 0;
    goto fc;
fb:
    if (Battle_GetUnitTable()[i] == 0) goto fnx;
    if (z6(Battle_GetUnitTable()[i]) != 0) goto fnx;
    if (f20(Battle_GetUnitTable()[i]) != 0) goto fnx;
    arr[n] = Battle_GetUnitTable()[i];
    n++;
fnx:
    i++;
fc:
    if (i < 12) goto fb;
afterfill:
    f38 = 0;
    j = 0;
    goto jc;
jb:
    h = arr[j];
    if (B != 0) {
        u1 = C;
        u2 = D;
    } else {
        u1 = Unit_GetBattleSlotProperty(h, 0x2e) & 0xff;
        u2 = Unit_GetBattleSlotProperty(h, 0x2f) & 0xff;
    }
    q = BattleMapObject_FindFirstEntryAtTile(A, u1, u2);
    goto qc;
qb:
    nxt = BattleMapObject_FindNextEntryAtTile(q, u1, u2);
    if (BattleMapObject_PassesUnitInteractionFilter(h) == 0) goto qn;
    if (f3c == 0) {
        UnitActor_RequestStatusIconFadeOut();
        if (f34 == 0) {
            BattleCalc_AcquireRuntime(SYS);
            do {
                d->fc(1);
            } while (BattleCalc_IsRuntimeReady(SYS) == 0);
            f34 = 1;
        }
        f3c = 1;
    }
    f38 = f38 | Unit_IsFlagFiveSet(h);
    w[cnt].b14 = f38;
    w[cnt].s10 = Unit_GetDisplacementAnimationId(h);
    x = BattleCalc_CallFunction(SYS, 4, 0x4001, &gBattleMapObjectTileInteractionQueryArgumentFormat, h, BattleMapObject_GetTileData(q), 0);
    y = BattleCalc_CallFunction(SYS, 0, 0x4001, &gBattleMapObjectTileInteractionProgramZeroArgumentFormat, h, BattleMapObject_GetTileData(q), x, 0);
    MI_CpuCopy8(Battle_GetContext() + 0x4c0 + 0xc000, w[cnt].f18, 0xc);
    MI_CpuCopy8(Battle_GetContext() + 0xb4 + 0xc400, w[cnt].f24, 0xc);
    w[cnt].s12 = Unit_GetStateAnimationId(h);
    w[cnt].h = h;
    w[cnt].q = q;
    w[cnt].x = x;
    w[cnt].y = y;
    cnt = (s32)((u32)cnt + 1);
qn:
    q = nxt;
qc:
    if (q != 0) goto qb;
    j++;
jc:
    if (j < n) goto jb;
    if (f3c == 0) return 0;
    if (f3c != 0) {
    if (f34 != 0) {
        BattleCalc_Release(SYS);
        f34 = 0;
    }
    UnitActor_CopyDirectionAndPlacementToBattleSlot(h);
    Obj_RunDismissibleMessagePrompt(0x90e3, -1, d);
    }
    if (B != 0 && cnt != 0) BattleVisual_BeginPresentationContext(Battle_GetContext(), 0, d);
    fl = 0;
    i = 0;
    goto c3;
b3:
    BattleMapObject_RunTileInteractionEffect(&w[i], u1, u2, d);
    BattleMapObject_TryClearTileData(BattleMapObject_UnlinkEntry(A, w[i].q));
    BattleMapObject_ReindexGroupEntries(2);
    BattleMapObject_ReindexGroupEntries(1);
    if (Unit_TestFlagSafe(w[i].h, 2) != 0) goto set;
    if (func_020621f8(w[i].h) == 0) goto n3;
set:
    fl = 1;
n3:
    i++;
c3:
    if (i < cnt) goto b3;
    f30 = 0;
    if (fl != 0) {
        if (f34 == 0) {
            BattleCalc_AcquireRuntime(SYS);
            do {
                d->fc(1);
            } while (BattleCalc_IsRuntimeReady(SYS) == 0);
            f34 = 1;
        }
        f30 = BattleMapObject_RunUnitHideAndItemDrops(w, cnt, 1, d, &head);
    }
    if (f38 != 0) goto l9a4;
    if (func_02063524(B) == 0) goto lad0;
l9a4:
    if (f34 == 0) {
        BattleCalc_AcquireRuntime(SYS);
        do {
            d->fc(1);
        } while (BattleCalc_IsRuntimeReady(SYS) == 0);
    }
    i = 0;
    goto c4;
b4:
    if (func_020621f8(w[i].h) == 0) goto n4;
    if (w[i].b14 != 0) goto do4;
    if (func_02063524(w[i].h) == 0) goto n4;
do4:
    Battle_CreateAndResolveUnitAbilityActionList(w[i].h, 0x3b, (u16)UnitType_FindAbilityEntryIndex(0x3b, 3), 3);
    BattleVisual_RunActionListPresentations(Battle_GetContext(), G(0x91c));
    Battle_ReleaseActionList(G(0x91c));
    G(0x91c) = 0;
    if (w[i].b14 == 0) func_02063574(w[i].h);
n4:
    i++;
c4:
    if (i < cnt) goto b4;
    BattleCalc_Release(SYS);
    UnitActor_CopyDirectionAndPlacementToBattleSlot(h);
    f34 = 0;
lad0:
    if (head != 0) {
        BattleVisual_RunMessageAndUnitSummaryList(head, d);
        goto hc1;
    hb1:
        q = head;
        head = List_Remove(q, q);
        Mem_Free(q);
    hc1:
        if (head != 0) goto hb1;
    }
    if (f34 != 0) BattleCalc_Release(SYS);
    if (B != 0 && cnt != 0) {
        BattleVisual_EndPresentationContext(Battle_GetContext(), d, f30, f30, 0);
        ScriptVm_PushArguments(G(0x910), &gBattleMapObjectPostInteractionEmptyArgumentFormat);
        ScriptVm_CallFunction(G(0x910), 3, 1);
        if (f30 != 0) {
            BattleVisual_BeginPresentationContext(Battle_GetContext(), 0, d);
            BattleMapObject_RunUnitHideAndItemDrops(w, cnt, 0, d, &head);
            BattleVisual_EndPresentationContext(Battle_GetContext(), d, 0, 0, 1);
        }
        if (head != 0) {
            BattleVisual_RunMessageAndUnitSummaryList(head, d);
            goto hc2;
        hb2:
            q = head;
            head = List_Remove(q, q);
            Mem_Free(q);
        hc2:
            if (head != 0) goto hb2;
        }
        i = 0;
        goto c5;
b5:
        UnitActor_QueueStateAnimationByUnit(SYS2, w[i].h, 0);
        i++;
c5:
        if (i < cnt) goto b5;
w5:
        d->fc(1);
        if (Battle_GetContext() == 0) fl = 1;
        else fl = UnitActor_AreAllQueuesEmpty(SYS2);
        if (fl == 0) goto w5;
        UnitActor_RequestStatusIconSelectionRebuild();
        UnitActor_RequestStatusIconFadeIn();
    }
    return f3c;
}
