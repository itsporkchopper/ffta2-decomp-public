#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinAbsArgumentFormat[];
extern s32 abs(s32);
s32 ScriptBuiltin_GetAbsoluteValue(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 value;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinAbsArgumentFormat, &value);
    vmView->intResult = abs(value);
    return 2;
}
