#include "script_vm.h"
#include "task.h"
typedef struct { u8 pad[4]; TaskRecord *parentTask; } BattleScriptCounterContextPrefix;
extern struct { TaskRecord *task; u32 counter; } gBattleScriptCounterTaskState;
extern void BattleScriptNative_RunCounterTask(TaskRecord *task);
s32 BattleScriptNative_StartCounterTask(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    TaskRecord *parentTask = ((BattleScriptCounterContextPrefix *)vmView->clientContext)->parentTask;
    if (parentTask != 0) {
        Task_Resume(parentTask);
        gBattleScriptCounterTaskState.counter = 0;
        gBattleScriptCounterTaskState.task = Task_Create(6, (u32)BattleScriptNative_RunCounterTask, 0, 0xa9);
    }
    return 2;
}
