#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinWriteSaveFlagArgumentFormat[];
extern void SaveData_SetFlag(u32, s32);
s32 ScriptBuiltin_WriteSaveFlag(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    if (vmView->restrictedMode != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinWriteSaveFlagArgumentFormat, &a, &b);
    SaveData_SetFlag((u16)a, b != 0);
    return 2;
}
