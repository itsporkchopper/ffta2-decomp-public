#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinDiscardFiveArgumentsFormat[];
s32 ScriptBuiltin_DiscardFiveArguments(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b, c, d, e;
    if (vmView->restrictedMode != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinDiscardFiveArgumentsFormat, &a, &b, &c, &d, &e);
    return 2;
}
