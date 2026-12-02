#include "script_vm.h"
typedef struct { u8 pad[8]; ScriptVm *vm; } ScriptVmTaskView;
extern const char gScriptFunctionTaskEmptyArgumentFormat[];
void ScriptVm_RunFunctionTask(ScriptVmTaskView *task)
{
    ScriptVmFunctionTask *record;
    ScriptVm *vm;
    vm = task->vm;
    record = vm->functionTaskList;
    goto cond;
body:
    if (record->task == task) goto done;
    record = record->next;
cond:
    if (record != 0) goto body;
done:
    if (record == 0) return;
    ScriptVm_PushArguments(vm, gScriptFunctionTaskEmptyArgumentFormat);
    ScriptVm_CallFunction(vm, record->functionId, 1);
}
