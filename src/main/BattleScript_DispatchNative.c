#include "script_vm_native.h"

extern const ScriptVmNativeEntry gBattleScriptNativeTable[];
extern void BattleScript_DispatchSecondaryNativeOrGameData(s32, s32);

void BattleScript_DispatchNative(s32 vm, s32 functionId)
{
    if (ScriptVm_DispatchNativeFunction((void *)(u32)vm, functionId, gBattleScriptNativeTable, 0x73) < 0) {
        BattleScript_DispatchSecondaryNativeOrGameData(vm, functionId);
    }
}
