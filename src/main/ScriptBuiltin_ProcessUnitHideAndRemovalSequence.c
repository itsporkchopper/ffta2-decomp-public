#include "types.h"

typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } G;

extern const char gScriptBuiltinProcessUnitHideAndRemovalSequenceArgumentFormatStorage[];
extern const char gScriptBuiltinUnitRemovalDropQueryArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern u32 Unit_GetProperty(u32, s32);
extern s32 Unit_TestFlagSafe(u32, s32);
extern G *Battle_GetContext(void);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern u32 BattleCalc_CallFunction(void *, s32, s32, const char *, u32);
extern void BattleCalc_Release(void *);
extern u32 Efx_RequestUnitHideSequenceResource(void);
extern void EfxPool_CreateInstanceFromHandle(u32);
extern void Efx_WaitForHandleReadyOrAbsent(u32, Vt *);
extern void BattleVisual_RunUnitHideOrEffectSequence(u32, u32, u32, Vt *);
extern void Efx_RequestHandleReleaseThunk(u32);
extern void Battle_BuildUnitOrder(void *, s32, s32, s32, u32 *, s32, s32);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_StartUnitStripUnitListTransition(u32 *, s32, s32);
extern void *UnitActor_FindByUnit(void *, u32);
extern void UnitActor_Release(void *, void *);
extern void Unit_FinalizeBattleRemoval(u32);
extern void BattleVisual_RequestItemIncrementAndShowDrop(u32, s32, s32, Vt *);

static inline BOOL chk(u32 id)
{
    return (Unit_GetProperty(id, 8) & 1) != 0;
}

s32 ScriptBuiltin_ProcessUnitHideAndRemovalSequence(void *vm, u32 functionId)
{
    u32 id;
    u8 pr[2];
    u32 r4;
    u32 r5;
    u32 r6;

    ScriptVm_ReadArguments(vm, gScriptBuiltinProcessUnitHideAndRemovalSequenceArgumentFormatStorage, &id);
    r4 = 0;
    Unit_GetTilePosition(id, &pr[1], &pr[0]);
    if (chk(id)) {
        BattleCalc_AcquireRuntime((u8 *)Battle_GetContext() + 0x6c + 0xc400);
        r4 = 1;
        for (;;) {
            if (BattleCalc_IsRuntimeReady((u8 *)Battle_GetContext() + 0x6c + 0xc400) != 0) break;
            Battle_GetContext()->vt->f(r4);
        }
        r4 = (u16)BattleCalc_CallFunction((u8 *)Battle_GetContext() + 0x6c + 0xc400, 4, 0x4007, gScriptBuiltinUnitRemovalDropQueryArgumentFormatStorage, id);
        BattleCalc_Release((u8 *)Battle_GetContext() + 0x6c + 0xc400);
    }
    r5 = Efx_RequestUnitHideSequenceResource();
    Efx_WaitForHandleReadyOrAbsent(r5, Battle_GetContext()->vt);
    EfxPool_CreateInstanceFromHandle(r5);
    r6 = Unit_TestFlagSafe(id, 2) != 0;
    BattleVisual_RunUnitHideOrEffectSequence(id, r5, r6, Battle_GetContext()->vt);
    Efx_RequestHandleReleaseThunk(r5);
    if (Unit_TestFlagSafe(id, 2) == 0) {
        Battle_BuildUnitOrder((u8 *)Battle_GetContext() + 0x380 + 0xc000, 0, 0x18, 0, &id, 1, 0x32);
        if (MenuGraphics_GetUnitStripState() != 0) {
            MenuGraphics_StartUnitStripUnitListTransition(&id, 1, 1);
            r5 = 1;
            do {
                Battle_GetContext()->vt->f(r5);
            } while (MenuGraphics_GetUnitStripState() != 1);
        }
        r5 = (u32)Battle_GetContext();
        UnitActor_Release((u8 *)r5 + 0x1b8 + 0x9c00, UnitActor_FindByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, id));
        Unit_FinalizeBattleRemoval(id);
    }
    if (r4 != 0) {
        BattleVisual_RequestItemIncrementAndShowDrop(r4, pr[1], pr[0], Battle_GetContext()->vt);
    }
    return 2;
}
