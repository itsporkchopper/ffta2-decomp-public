#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinDiscardDebugPrintfFormat[];
s32 ScriptBuiltin_DiscardDebugPrintf(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    if (vmView->restrictedMode != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinDiscardDebugPrintfFormat, &a, &b);
    return 2;
}
