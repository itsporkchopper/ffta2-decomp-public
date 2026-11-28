#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } G;
typedef struct { s32 f0; s32 f4; } L;
extern const char gBattleUnitStateChangeDropQueryArgumentFormat[];
extern G *Battle_GetContext(void);
extern void BattleVisual_EnsureDisplayRuntime(Vt *);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Unit_GetDirection(s32);
extern void UnitActor_QueueAnimationByUnit(s32, u16, s32, u32, s32);
extern void UnitActor_QueueStateChangeSoundEffectByUnit(s32, s32, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
extern s32 BattleVisual_ApplyUnitStateChangeEffects(void *, s32, s32, s32, s32, s32, s32, s32, u16, s32, s32, L *);
extern void UnitActor_QueueAnimationWaitByUnit(s32);
extern void BattleVisual_QueueUnitValueIndicator(s32, s32, s32, s32);
extern void UnitActor_QueueStateAnimationWithFlagsClearedByUnit(void *, s32, s32);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
extern void BattleVisual_ReleaseDisplayRuntime(void);
extern s32 Unit_TestStateFlagOne(s32);
extern s32 Unit_TestFlagSafe(s32, s32);
extern s32 Unit_CanTriggerEquipmentRecovery(s32);
extern void BattleVisual_BeginPresentationContext(void *, s32, Vt *);
extern void *Efx_RequestUnitHideSequenceResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(void *, Vt *);
extern void EfxPool_CreateInstanceFromHandle(void *);
extern u32 Unit_GetProperty(s32, s32);
extern void BattleVisual_RunUnitHideOrEffectSequence(s32, void *, u32, Vt *);
extern void Efx_RequestHandleReleaseThunk(void *);
extern u32 UnitType_FindAbilityEntryIndex(s32, s32);
extern void Battle_ExecuteAndPresentUnitAbility(s32, s32, u32, s32);
extern void Unit_RecordEquipmentRecoveryUse(s32);
extern u32 BattleCalc_CallFunction(void *, s32, s32, const char *, s32);
extern void BattleCalc_Release(void *);
extern void BattleVisual_RequestItemIncrementAndShowDrop(u32, s32, s32, Vt *);
extern void Battle_BuildUnitOrder(void *, s32, s32, s32, s32 *, s32, s32);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_StartUnitStripUnitListTransition(s32 *, s32, s32);
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_Release(void *, void *);
extern void Unit_FinalizeBattleRemoval(s32);
extern void BattleVisual_EndPresentationContext(void *, Vt *, s32, s32, s32);
extern void MenuGraphics_ReloadCachedUnitResources(void);
extern void UnitActor_QueueStateAnimationByUnit(void *, s32, s32);
extern void MenuGraphics_ClearEligibleUnitStripExitMarks(void);
static inline BOOL c400(s32 p) { return (Unit_GetProperty(p, 8) & 0x400) != 0; }
static inline BOOL c1(s32 p) { return (Unit_GetProperty(p, 8) & 1) != 0; }
s32 BattleVisual_RunUnitStateChangeSequence(u8 *a0, Vt *vt, s32 p2, s32 p3, s32 p4, u16 p5, s32 p6, s32 p7, s32 p8, s32 p9)
{
    u32 r4 = 1;
    u32 r5, r6, r7;
    L loc;
    u8 q[2];
    BattleVisual_EnsureDisplayRuntime(vt);
    Unit_GetTilePosition(p2, &q[1], &q[0]);
    if (p5 != 0xff) UnitActor_QueueAnimationByUnit(p2, p5, Unit_GetDirection(p2), 0, 0);
    if (p6 != 0) {
        UnitActor_QueueStateChangeSoundEffectByUnit(p2, 0x27, 0);
    } else {
        UnitActor_QueueStateChangeSoundEffectByUnit(p2, 0x12, 0);
    }
    for (;;) {
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, p2) != 0) break;
        vt->f(1);
    }
    r7 = 0;
    if (BattleVisual_ApplyUnitStateChangeEffects(a0, p2, p2, p7, p8, r7, p4, r7, p5, 1, r7, &loc) != 0) UnitActor_QueueAnimationWaitByUnit(p2);
    BattleVisual_QueueUnitValueIndicator(p2, p3, 0, p6);
    UnitActor_QueueAnimationWaitByUnit(p2);
    UnitActor_QueueStateAnimationWithFlagsClearedByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, p2, 1);
    for (;;) {
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, p2) != 0 && BattleVisual_IsActiveDisplayListEmptyOrAbsent() != 0) break;
        vt->f(1);
    }
    BattleVisual_ReleaseDisplayRuntime();
    for (;;) {
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, p2) != 0) break;
        vt->f(1);
    }
    if (Unit_TestStateFlagOne(p2) != 0 || Unit_TestFlagSafe(p2, 2) != 0) {
        r6 = 0;
        if (Unit_TestFlagSafe(p2, 2) != 0) r7 = 1; else r7 = r6;
        if (p9 != 0 || Unit_CanTriggerEquipmentRecovery(p2) != 0) r7 |= 0x80;
        BattleVisual_BeginPresentationContext(a0, 0, vt);
        r5 = 0;
        if ((r7 & 0x7f) == 1) {
            void *h = Efx_RequestUnitHideSequenceResource();
            r5 = (u32)h;
            Efx_WaitForHandleReadyOrAbsent(h, Battle_GetContext()->vt);
            EfxPool_CreateInstanceFromHandle(h);
        }
        if (p9 != 0 || Unit_CanTriggerEquipmentRecovery(p2) != 0 || !c400(p2)) {
            BattleVisual_RunUnitHideOrEffectSequence(p2, (void *)r5, r7, Battle_GetContext()->vt);
        }
        if (r5 != 0) Efx_RequestHandleReleaseThunk((void *)r5);
        if (p9 != 0 || Unit_CanTriggerEquipmentRecovery(p2) != 0) {
            Battle_ExecuteAndPresentUnitAbility(p2, 0x3b, (u16)UnitType_FindAbilityEntryIndex(0x3b, 3), 3);
            if (Unit_CanTriggerEquipmentRecovery(p2) != 0) Unit_RecordEquipmentRecoveryUse(p2);
        } else {
            if (!c400(p2) && c1(p2) && Unit_TestFlagSafe(p2, 2) == 0) {
                r6 = (u16)BattleCalc_CallFunction(a0 + 0x6c + 0xc400, 4, 0x4007, gBattleUnitStateChangeDropQueryArgumentFormat, p2);
            }
            BattleCalc_Release((u8 *)Battle_GetContext() + 0x6c + 0xc400);
            if (r6 != 0) BattleVisual_RequestItemIncrementAndShowDrop(r6, q[1], q[0], vt);
            if (Unit_TestFlagSafe(p2, 2) == 0 && !c400(p2)) {
                Battle_BuildUnitOrder((u8 *)Battle_GetContext() + 0x380 + 0xc000, 0, 0x18, 0, &p2, 1, 0x32);
                if (MenuGraphics_GetUnitStripState() != 0) {
                    MenuGraphics_StartUnitStripUnitListTransition(&p2, 1, 1);
                    do {
                        Battle_GetContext()->vt->f(1);
                    } while (MenuGraphics_GetUnitStripState() != 1);
                }
                {
                    G *g = Battle_GetContext();
                    void *h = UnitActor_FindByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, p2);
                    UnitActor_Release((u8 *)g + 0x1b8 + 0x9c00, h);
                }
                Unit_FinalizeBattleRemoval(p2);
                r4 = 0;
            }
        }
        BattleVisual_EndPresentationContext(a0, vt, 0, 0, 0);
    } else {
        BattleCalc_Release((u8 *)Battle_GetContext() + 0x6c + 0xc400);
    }
    if (MenuGraphics_GetUnitStripState() != 0) MenuGraphics_ReloadCachedUnitResources();
    if (r4 != 0) UnitActor_QueueStateAnimationByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, p2, 0);
    goto cond;
body:
    Battle_GetContext()->vt->f(1);
cond:
    if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, p2) == 0) goto body;
    MenuGraphics_ClearEligibleUnitStripExitMarks();
    return 1;
}
