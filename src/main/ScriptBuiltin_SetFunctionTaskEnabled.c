#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinFunctionTaskEnableArgumentFormat[];
extern void *List_FindByKey(void *, u32);
extern void *List_Prepend(void *, void *);
extern void *Task_Create(u32, void *, u32, u32);
extern void Task_Kill(void *);
extern void ScriptVm_RunFunctionTask(void *);
s32 ScriptBuiltin_SetFunctionTaskEnabled(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 a;
    s32 b;
    ScriptVmFunctionTask *n;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFunctionTaskEnableArgumentFormat, &a, &b);
    n = List_FindByKey(vmView->functionTaskList, a);
    if (b != 0) {
        if (n == 0) {
            n = ScriptVm_FindFreeFunctionTaskSlot(vmView);
            n->functionId = a;
            n->useCount++;
            n->task = Task_Create(5, ScriptVm_RunFunctionTask, 0, 0xa9);
            *(ScriptVm **)((u8 *)n->task + 8) = vmView;
            vmView->functionTaskList = List_Prepend(vmView->functionTaskList, n);
        }
    } else if (n != 0) {
        Task_Kill(n->task);
        n->task = 0;
        n->useCount--;
        vmView->functionTaskList = List_FindByKey(vmView->functionTaskList, (u32)n);
    }
    return 2;
}
