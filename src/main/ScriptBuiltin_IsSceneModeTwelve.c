#include "types.h"
#include "script_vm.h"
extern s32 EventScript_GetSceneMode(void);
s32 ScriptBuiltin_IsSceneModeTwelve(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = (EventScript_GetSceneMode() == 0xc) ? 1 : 0;
    return 2;
}
