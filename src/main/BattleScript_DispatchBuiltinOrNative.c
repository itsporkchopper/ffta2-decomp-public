#include "script_vm_native.h"

extern const ScriptVmNativeEntry gBattleScriptBuiltinDispatchTable[];
extern ScriptVmNativeFunction BattleScript_DispatchNative;

s32 BattleScript_DispatchBuiltinOrNative(void *vmContext, u32 functionId)
{
    s32 status = ScriptVm_DispatchNativeFunction(vmContext, functionId, gBattleScriptBuiltinDispatchTable, 0x8a);
    if (status >= 0) return status;
    return BattleScript_DispatchNative(vmContext, functionId);
}
