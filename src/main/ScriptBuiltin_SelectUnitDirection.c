#include "task.h"
#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinSelectUnitDirectionArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern s32 Unit_UsesFixedSpriteFacing(s32 unit);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 unit);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection);
extern void Sound_PlayMenuEffect(s32 effectId);
extern void Battle_InitializeUnitAiRuntime(s32 actingUnit, u32 waitContext, s32 controlFlags);
extern s32 Battle_IsUnitAiScriptWorkerPending(void);
extern void Battle_ReleaseUnitAiRuntime(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern s32 Battle_RunUnitDirectionSelection(u8 *actorManager, u8 *unitActor, s32 b, s32 cancelEnabled, s32 unitWindowSelectionEnabled, u32 taskContext);
extern void UnitActor_QueueStateAnimationByUnit(u8 *actorManager, s32 unit, s32 pauseAtFirstFrame);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, s32 unit);
#pragma opt_propagation off
s32 ScriptBuiltin_SelectUnitDirection(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    s32 unit, cancelEnabled, b, unitWindowSelectionEnabled;
    u8 *unitActor;
    BattleContext *battleContext;
    s32 t;
    ScriptVm_ReadArguments(self, gScriptBuiltinSelectUnitDirectionArgumentFormat, &unit, &b, &cancelEnabled, &unitWindowSelectionEnabled);
    if (Unit_UsesFixedSpriteFacing(unit) != 0) {
        if (Battle_UsesAutomaticUnitCommandInput(unit) != 0) {
            u32 battleTask = (u32)Battle_GetContext()->task;
            t = 0;
            Task_WaitForInputOrTimeout((TaskRecord *)battleTask, 4, 1, 0xa9, (void *)t);
        }
        Battle_SetUnitWindowSelectionFromUnit(0, 0);
        Sound_PlayMenuEffect(1);
        self->intResult = 1;
        return 2;
    }
    if (Battle_UsesAutomaticUnitCommandInput(unit) != 0) {
        if (unitWindowSelectionEnabled != 0) Battle_SetUnitWindowSelectionFromUnit(unit, 1);
        if ((u32)Battle_GetContext()->actionCommandQueue == 0) {
            Battle_InitializeUnitAiRuntime(unit, (u32)Battle_GetContext()->task, 4);
            t = 1;
        w:
            if (Battle_IsUnitAiScriptWorkerPending() != 0) {
                Battle_GetContext()->task->yield(t);
                goto w;
            }
            Battle_ReleaseUnitAiRuntime();
        }
    }
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor != 0) {
        battleContext = Battle_GetContext();
        self->intResult = Battle_RunUnitDirectionSelection((u8 *)&battleContext->actorManager, unitActor, b, cancelEnabled, unitWindowSelectionEnabled, (u32)Battle_GetContext()->task);
        if (self->intResult == 0) {
            UnitActor_QueueStateAnimationByUnit((u8 *)&Battle_GetContext()->actorManager, unit, 0);
            t = 1;
            goto c1;
        b1:
            Battle_GetContext()->task->yield(t);
        c1:
            if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0) goto b1;
        }
    }
    return 2;
}
