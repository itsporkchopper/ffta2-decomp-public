#include "script_vm.h"
extern void Task_Kill(void *);
extern void Mem_Free(void *);
ScriptVmProgram *ScriptVm_Destroy(ScriptVm *vm) {
    ScriptVmFunctionTask *functionTask;
    ScriptVmProgram *program;
    program = vm->program;
    functionTask = vm->functionTaskList;
    goto cond;
body:
    Task_Kill(functionTask->task);
    functionTask = functionTask->next;
cond:
    if (functionTask != 0) goto body;
    Mem_Free(vm);
    return program;
}
