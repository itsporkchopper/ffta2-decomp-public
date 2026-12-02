#include "types.h"
#include "script_vm.h"
extern s32 EventScript_GetSceneMode(void);
s32 ScriptBuiltin_IsSceneModeSixteen(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = EventScript_GetSceneMode() == 0x10;
    return 2;
}
