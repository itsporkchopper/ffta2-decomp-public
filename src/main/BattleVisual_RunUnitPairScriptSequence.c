#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } BattlePairScriptTaskYieldView;
typedef struct { u32 scriptVmAddress, scriptContextAddress, scriptTaskFinished; } BattlePairScriptTaskState;
typedef struct { u32 scriptTaskAddress, parentTaskAddress; u8 pad[0x108]; u32 effectHandle; u8 pad2[0x104]; } BattlePairScriptContextAccessView;
typedef struct { u8 pad[8]; BattlePairScriptTaskState *scriptTaskState; } BattlePairScriptTaskUserDataView;
extern void MapCursor_SetMode(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Battle_RequestFirstCachedOrderUnitPreviewAndWait(BattlePairScriptTaskYieldView *);
extern void BattleVisual_BeginPresentationContext(u8 *, u32, BattlePairScriptTaskYieldView *);
extern void UnitActorManager_SetPaletteUpdatesWithRefresh(void *, u32);
extern u32 BattleVisual_RequestUnitPairEffectResourceMode2(void);
extern u32 BattleVisual_RequestUnitPairEffectResourceMode3(void);
extern void BattleVisual_CreateUnitPairEffectInstanceModeTwo(u32, u32);
extern void BattleVisual_CreateUnitPairEffectInstanceModeThree(u32, u32);
extern void Efx_WaitForHandleReadyOrAbsent(u32, BattlePairScriptTaskYieldView *);
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern s32 Dir_FromDelta(s32, s32);
extern s32 Unit_GetDirection(u32);
extern u32 File_ReadAllocated(const void *, u32 *, BattlePairScriptTaskYieldView *, u32);
extern u32 ScriptVm_GetContextSizeForProgram(u32, u32);
extern u8 *Mem_AllocHeap5(u32);
extern void ScriptVm_BindProgram(void *, u32, u32, void *);
extern BattlePairScriptTaskUserDataView *Task_Create(u32, void *, u32, u32);
extern void BattleScript_RunActionProgramTask(void);
extern void BattleScript_DispatchNative(void);
extern void ScriptVm_PrepareEntryCall(void *, const void *, u32, u32, s32);
extern void Task_Pause(BattlePairScriptTaskYieldView *);
extern u32 Unit_GetProperty(u32, u32);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *);
extern void Efx_WaitForHandleFinishedOrAbsent(u32, BattlePairScriptTaskYieldView *);
extern u32 UnitActor_FindByUnit(void *, u32);
extern void UnitActor_Release(void *, u32);
extern void Battle_BuildUnitOrder(void *, u32, u32, u32, u32 *, u32, u32);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_StartUnitStripUnitListTransition(u32 *, u32, u32);
extern void Unit_RemoveFromBattle(u32);
extern void MenuGraphics_ClearEligibleUnitStripExitMarks(void);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32);
extern void BattleVisual_EndPresentationContext(u8 *, BattlePairScriptTaskYieldView *, u32, u32, u32);
extern const u8 gBattleCrideOffScriptPath[];
extern const u8 gBattleCrideScriptPath[];
extern const u8 gBattleVisualUnitPairScriptEntryArgumentFormat[];
void BattleVisual_RunUnitPairScriptSequence(u8 *battleContext, BattlePairScriptTaskYieldView *presentationTask, u32 actingUnit, u32 pairedUnit, u32 useTypeResetScript)
{
    u32 (*requestEffectResource)(void) = useTypeResetScript ? BattleVisual_RequestUnitPairEffectResourceMode2 : BattleVisual_RequestUnitPairEffectResourceMode3;
    void (*createEffectInstance)(u32, u32) = useTypeResetScript ? BattleVisual_CreateUnitPairEffectInstanceModeTwo : BattleVisual_CreateUnitPairEffectInstanceModeThree;
    u8 actingTileX, actingTileY, pairedTileX, pairedTileY;
    u32 sz;
    BattlePairScriptTaskState scriptTaskState;
    BattlePairScriptContextAccessView scriptContext;
    u32 effectHandle;
    s32 scriptDirection;
    u32 scriptProgramAddress;
    u8 *scriptVmStorage;
    BattlePairScriptTaskUserDataView *scriptTask;
    s32 one;
    MapCursor_SetMode(0);
    MI_CpuFill8(&scriptTaskState, 0, 0xc);
    MI_CpuFill8(&scriptContext, 0, 0x218);
    Battle_RequestFirstCachedOrderUnitPreviewAndWait(presentationTask);
    BattleVisual_BeginPresentationContext(battleContext, 0, presentationTask);
    UnitActorManager_SetPaletteUpdatesWithRefresh(battleContext + 0x1b8 + 0x9c00, 1);
    effectHandle = requestEffectResource();
    scriptContext.effectHandle = effectHandle;
    Efx_WaitForHandleReadyOrAbsent(effectHandle, presentationTask);
    Unit_GetTilePosition(actingUnit, &actingTileX, &actingTileY);
    if (pairedUnit != 0) {
        Unit_GetTilePosition(pairedUnit, &pairedTileX, &pairedTileY);
        scriptDirection = Dir_FromDelta((s8)(pairedTileX - actingTileX), (s8)(pairedTileY - actingTileY));
    } else {
        scriptDirection = Unit_GetDirection(actingUnit);
    }
    if (useTypeResetScript != 0) {
        scriptProgramAddress = File_ReadAllocated(gBattleCrideOffScriptPath, &sz, presentationTask, 1);
    } else {
        scriptProgramAddress = File_ReadAllocated(gBattleCrideScriptPath, &sz, presentationTask, 1);
    }
    sz = ScriptVm_GetContextSizeForProgram(scriptProgramAddress, 0x800);
    scriptVmStorage = Mem_AllocHeap5(sz);
    MI_CpuFill8(scriptVmStorage, 0, sz);
    ScriptVm_BindProgram(scriptVmStorage, scriptProgramAddress, 0x800, BattleScript_DispatchNative);
    scriptTask = Task_Create(5, BattleScript_RunActionProgramTask, 0x1000, 0xa9);
    scriptTask->scriptTaskState = &scriptTaskState;
    scriptTaskState.scriptContextAddress = (u32)&scriptContext;
    scriptContext.scriptTaskAddress = (u32)scriptTask;
    scriptContext.parentTaskAddress = (u32)presentationTask;
    scriptTaskState.scriptVmAddress = (u32)scriptVmStorage;
    ScriptVm_PrepareEntryCall(scriptVmStorage, gBattleVisualUnitPairScriptEntryArgumentFormat, actingUnit, pairedUnit, scriptDirection);
    Task_Pause(presentationTask);
    presentationTask->yieldCallback(1);
    createEffectInstance(effectHandle, (u8)Unit_GetProperty(pairedUnit ? pairedUnit : actingUnit, 2));
    one = 1;
    goto c1;
b1:
    presentationTask->yieldCallback(one);
c1:
    if (((volatile BattlePairScriptTaskState *)&scriptTaskState)->scriptTaskFinished == 0) goto b1;
    goto c2;
b2:
    presentationTask->yieldCallback(one);
c2:
    {
        u8 *battleContextForQueueWait = Battle_GetContext();
        s32 actorQueuesEmpty;
        if (battleContextForQueueWait == 0) actorQueuesEmpty = one;
        else actorQueuesEmpty = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
        if (actorQueuesEmpty == 0) goto b2;
    }
    presentationTask->yieldCallback(1);
    Efx_WaitForHandleFinishedOrAbsent(effectHandle, presentationTask);
    goto c3;
b3:
    presentationTask->yieldCallback(one);
c3:
    if (*(u32 *)(Battle_GetContext() + 0x3000 + 0xdd0) != 0) goto b3;
    if (pairedUnit != 0) {
        UnitActor_Release(battleContext + 0x1b8 + 0x9c00, UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, pairedUnit));
        Battle_BuildUnitOrder(battleContext + 0x380 + 0xc000, 0, 0x18, 0, &pairedUnit, 1, *(u16 *)(battleContext + 0xc400 + 0x66));
        if (MenuGraphics_GetUnitStripState() != 0) {
            MenuGraphics_StartUnitStripUnitListTransition(&pairedUnit, 1, 1);
            do {
                presentationTask->yieldCallback(1);
            } while (MenuGraphics_GetUnitStripState() != 1);
        }
        Unit_RemoveFromBattle(pairedUnit);
        MenuGraphics_ClearEligibleUnitStripExitMarks();
    }
    UnitActor_CopyDirectionAndPlacementToBattleSlot(actingUnit);
    BattleVisual_EndPresentationContext(battleContext, presentationTask, 0, 0, 0);
}
