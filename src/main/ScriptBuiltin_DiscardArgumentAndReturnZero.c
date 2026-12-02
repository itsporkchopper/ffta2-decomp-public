#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinDiscardArgumentAndReturnZeroFormat[];
s32 ScriptBuiltin_DiscardArgumentAndReturnZero(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinDiscardArgumentAndReturnZeroFormat, &a);
    vmView->intResult = 0;
    return 2;
}
