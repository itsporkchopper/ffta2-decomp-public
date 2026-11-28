#include "script_vm_native.h"
extern const ScriptVmNativeEntry gBattleScriptBuiltinDispatchTable[];
extern void BattleScript_DispatchNative(s32, s32);
void BattleScript_DispatchBuiltinOrNative(s32 a, s32 b)
{
    if (ScriptVm_DispatchNativeFunction((void *)(u32)a, b, gBattleScriptBuiltinDispatchTable, 0x8a) < 0) {
        BattleScript_DispatchNative(a, b);
    }
}
