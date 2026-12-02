#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinReadSavedByteArgumentFormat[];
extern s32 SaveData_GetByteVariable(u32);
s32 ScriptBuiltin_ReadSavedByte(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinReadSavedByteArgumentFormat, &a);
    vmView->intResult = SaveData_GetByteVariable((u16)a);
    return 2;
}
