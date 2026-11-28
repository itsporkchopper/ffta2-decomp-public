#include "script_vm_native.h"

extern const ScriptVmNativeEntry gBattleScriptSecondaryNativeDispatchEntries[];
extern s32 ScriptBuiltin_DispatchGameDataOperations(s32 a, s32 b);

s32 BattleScript_DispatchSecondaryNativeOrGameData(s32 a, s32 b)
{
    if (ScriptVm_DispatchNativeFunction((void *)(u32)a, b, gBattleScriptSecondaryNativeDispatchEntries, 5) >= 0) return;
    ScriptBuiltin_DispatchGameDataOperations(a, b);
}
