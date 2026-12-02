#include "menu_graphics_unit_strip_transition.h"
#include "battle_context.h"
#include "unit.h"
#include "script_vm.h"

typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;

extern const char gScriptBuiltinProcessUnitHideAndRemovalSequenceArgumentFormatStorage[];
extern const char gScriptBuiltinUnitRemovalDropQueryArgumentFormatStorage[];
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern u32 Unit_GetProperty(u32, s32);
extern s32 Unit_TestFlagSafe(u32, s32);
extern BattleContext *Battle_GetContext(void);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern u32 BattleCalc_CallFunction(void *, s32, s32, const char *, u32);
extern void BattleCalc_Release(void *);
extern s32 Efx_RequestUnitHideSequenceResource(void);
extern void EfxPool_CreateInstanceFromHandle(u32);
extern void Efx_WaitForHandleReadyOrAbsent(u32, TaskYieldPrefixView *);
extern void BattleVisual_RunUnitHideOrEffectSequence(u32, u32, u32, TaskYieldPrefixView *);
extern void Efx_RequestHandleReleaseThunk(u32);
extern void Battle_BuildUnitOrder(void *, s32, s32, s32, u32 *, s32, s32);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void *UnitActor_FindByUnit(void *, u32);
extern void UnitActor_Release(void *, void *);
extern void Unit_FinalizeBattleRemoval(u32);
extern void BattleVisual_RequestItemIncrementAndShowDrop(u32, s32, s32, TaskYieldPrefixView *);

static inline BOOL chk(u32 unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}

s32 ScriptBuiltin_ProcessUnitHideAndRemovalSequence(void *vm, u32 functionId)
{
    u32 unit;
    u8 unitTileYX[2];
    u32 dropQueryResult;
    u32 r5;
    u32 hidePlaybackFlags;

    ScriptVm_ReadArguments(vm, gScriptBuiltinProcessUnitHideAndRemovalSequenceArgumentFormatStorage, &unit);
    dropQueryResult = 0;
    Unit_GetTilePosition(unit, &unitTileYX[1], &unitTileYX[0]);
    if (chk(unit)) {
        BattleCalc_AcquireRuntime((u8 *)&Battle_GetContext()->calcRuntime);
        dropQueryResult = 1;
        for (;;) {
            if (BattleCalc_IsRuntimeReady((u8 *)&Battle_GetContext()->calcRuntime) != 0) break;
            Battle_GetContext()->task->yield(dropQueryResult);
        }
        dropQueryResult = (u16)BattleCalc_CallFunction((u8 *)&Battle_GetContext()->calcRuntime, 4, 0x4007, gScriptBuiltinUnitRemovalDropQueryArgumentFormatStorage, unit);
        BattleCalc_Release((u8 *)&Battle_GetContext()->calcRuntime);
    }
    r5 = Efx_RequestUnitHideSequenceResource();
    Efx_WaitForHandleReadyOrAbsent(r5, (*(TaskYieldPrefixView * *)&Battle_GetContext()->task));
    EfxPool_CreateInstanceFromHandle(r5);
    hidePlaybackFlags = Unit_TestFlagSafe(unit, 2) != 0;
    BattleVisual_RunUnitHideOrEffectSequence(unit, r5, hidePlaybackFlags, (*(TaskYieldPrefixView * *)&Battle_GetContext()->task));
    Efx_RequestHandleReleaseThunk(r5);
    if (Unit_TestFlagSafe(unit, 2) == 0) {
        Battle_BuildUnitOrder((u8 *)&Battle_GetContext()->actorManager.unk_25c8, 0, 0x18, 0, &unit, 1, 0x32);
        if (MenuGraphics_GetUnitStripState() != 0) {
            MenuGraphics_StartUnitStripUnitListTransition(&unit, 1, 1);
            r5 = 1;
            do {
                Battle_GetContext()->task->yield(r5);
            } while (MenuGraphics_GetUnitStripState() != 1);
        }
        r5 = (u32)(void *)Battle_GetContext();
        UnitActor_Release((u8 *)r5 + 0x1b8 + 0x9c00, UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit));
        Unit_FinalizeBattleRemoval(unit);
    }
    if (dropQueryResult != 0) {
        BattleVisual_RequestItemIncrementAndShowDrop(dropQueryResult, unitTileYX[1], unitTileYX[0], (*(TaskYieldPrefixView * *)&Battle_GetContext()->task));
    }
    return 2;
}
