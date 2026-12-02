#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinWriteSavedByteArgumentFormat[];
extern void SaveData_SetByteVariable(u32, u32);
s32 ScriptBuiltin_WriteSavedByte(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    if (vmView->restrictedMode != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinWriteSavedByteArgumentFormat, &a, &b);
    SaveData_SetByteVariable((u16)a, (u8)b);
    return 2;
}
