#include "script_vm_native.h"

extern const ScriptVmNativeEntry gBattleScriptNativeTable[];
extern ScriptVmNativeFunction BattleScript_DispatchSecondaryNativeOrGameData;

s32 BattleScript_DispatchNative(void *vmContext, u32 functionId)
{
    s32 status = ScriptVm_DispatchNativeFunction(vmContext, functionId, gBattleScriptNativeTable, 0x73);
    if (status >= 0) return status;
    return BattleScript_DispatchSecondaryNativeOrGameData(vmContext, functionId);
}
