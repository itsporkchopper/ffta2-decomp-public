#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinDiscardFourArgumentsAndReturnZeroFormat[];
s32 ScriptBuiltin_DiscardFourArgumentsAndReturnZero(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b, c, d;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinDiscardFourArgumentsAndReturnZeroFormat, &a, &b, &c, &d);
    vmView->intResult = 0;
    return 2;
}
