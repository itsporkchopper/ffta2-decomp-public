#include "script_vm_native.h"
#include "types.h"
typedef struct N { struct N *next; u32 a; s32 cnt; u32 key; void *h; } N;
typedef struct { u8 pad[0x220]; void *list; } S;
extern const char gScriptBuiltinFunctionTaskEnableArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void *List_FindByKey(void *, u32);
extern void *List_Prepend(void *, void *);
extern N *ScriptVm_FindFreeFunctionTaskSlot(S *);
extern void *Task_Create(u32, void *, u32, u32);
extern void Task_Kill(void *);
extern void ScriptVm_RunFunctionTask(void *);
s32 ScriptBuiltin_SetFunctionTaskEnabled(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    u32 a;
    s32 b;
    N *n;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFunctionTaskEnableArgumentFormat, &a, &b);
    n = List_FindByKey(vmView->list, a);
    if (b != 0) {
        if (n == 0) {
            n = ScriptVm_FindFreeFunctionTaskSlot(vmView);
            n->key = a;
            n->cnt++;
            n->h = Task_Create(5, ScriptVm_RunFunctionTask, 0, 0xa9);
            *(S **)((u8 *)n->h + 8) = vmView;
            vmView->list = List_Prepend(vmView->list, n);
        }
    } else if (n != 0) {
        Task_Kill(n->h);
        n->h = 0;
        n->cnt--;
        vmView->list = List_FindByKey(vmView->list, (u32)n);
    }
    return 2;
}
