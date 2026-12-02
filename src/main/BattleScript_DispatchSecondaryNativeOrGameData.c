#include "script_vm_native.h"

extern const ScriptVmNativeEntry gBattleScriptSecondaryNativeDispatchEntries[];
extern ScriptVmNativeFunction ScriptBuiltin_DispatchGameDataOperations;

s32 BattleScript_DispatchSecondaryNativeOrGameData(void *vmContext, u32 functionId)
{
    s32 status = ScriptVm_DispatchNativeFunction(vmContext, functionId, gBattleScriptSecondaryNativeDispatchEntries, 5);
    if (status >= 0) return status;
    return ScriptBuiltin_DispatchGameDataOperations(vmContext, functionId);
}
