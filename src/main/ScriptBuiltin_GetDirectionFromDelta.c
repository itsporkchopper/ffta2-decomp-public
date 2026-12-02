#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinGetDirectionFromDeltaArgumentFormat[];
extern s32 Dir_FromDelta(s8, s8);
s32 ScriptBuiltin_GetDirectionFromDelta(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetDirectionFromDeltaArgumentFormat, &a, &b);
    vmView->intResult = Dir_FromDelta(a, b);
    return 2;
}
