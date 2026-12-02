#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinRequestProgramFileReplacementArgumentFormatStorage[];
s32 ScriptBuiltin_RequestProgramFileReplacement(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    if (vmView->restrictedMode != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRequestProgramFileReplacementArgumentFormatStorage, &a);
    vmView->replacementProgramPath = (void *)a;
    return 3;
}
