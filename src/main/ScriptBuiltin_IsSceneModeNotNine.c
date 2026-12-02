#include "types.h"
#include "script_vm.h"
extern s32 EventScript_GetSceneMode(void);
s32 ScriptBuiltin_IsSceneModeNotNine(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    self->intResult = EventScript_GetSceneMode() != 9;
    return 2;
}
