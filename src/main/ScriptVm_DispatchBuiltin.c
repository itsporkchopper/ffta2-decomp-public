#include "script_vm_native.h"
extern const ScriptVmNativeEntry gScriptBuiltinTable[];
s32 ScriptVm_DispatchBuiltin(void *vm, u32 functionId)
{
    s32 status = ScriptVm_DispatchNativeFunction(vm, functionId, gScriptBuiltinTable, 0x1c);
    if (status < 0) status = 2;
    return status;
}
