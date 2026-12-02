#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern s32 EventScript_IsQueueActive(void);
s32 ScriptBuiltin_IsEventQueueActive(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = EventScript_IsQueueActive();
    return 2;
}
