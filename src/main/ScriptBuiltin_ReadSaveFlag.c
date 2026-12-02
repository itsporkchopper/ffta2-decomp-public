#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinReadSaveFlagArgumentFormat[];
extern s32 SaveData_GetFlag(u32);
s32 ScriptBuiltin_ReadSaveFlag(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinReadSaveFlagArgumentFormat, &a);
    vmView->intResult = SaveData_GetFlag((u16)a);
    return 2;
}
