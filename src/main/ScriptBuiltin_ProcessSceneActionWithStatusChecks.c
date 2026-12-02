#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinProcessSceneActionWithStatusChecksArgumentFormat[];
extern s32 EventScript_ProcessSceneActionWithStatusChecks(s32 sceneAction);
s32 ScriptBuiltin_ProcessSceneActionWithStatusChecks(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    s32 a;
    s32 v;
    ScriptVm_ReadArguments(self, gScriptBuiltinProcessSceneActionWithStatusChecksArgumentFormat, &a);
    switch (a) {
    case 1: v = 1; break;
    case 2: v = 2; break;
    case 3: v = 4; break;
    case 4: v = 3; break;
    default:
        self->intResult = 0;
        return 2;
    }
    self->intResult = EventScript_ProcessSceneActionWithStatusChecks(v) != 0 ? 3 : 0;
    return 2;
}
