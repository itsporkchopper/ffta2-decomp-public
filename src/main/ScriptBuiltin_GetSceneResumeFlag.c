#include "types.h"
#include "script_vm.h"
extern s32 EventScript_GetSceneResumeFlag(void);
s32 ScriptBuiltin_GetSceneResumeFlag(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = EventScript_GetSceneResumeFlag();
    return 2;
}
