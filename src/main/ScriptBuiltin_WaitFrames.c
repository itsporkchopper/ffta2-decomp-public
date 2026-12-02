#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinWaitFramesArgumentFormat[];
s32 ScriptBuiltin_WaitFrames(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 frameCount;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinWaitFramesArgumentFormat, &frameCount);
    vmView->waitFrames = frameCount;
    return 1;
}
