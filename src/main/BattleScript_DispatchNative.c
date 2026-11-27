#include "types.h"

extern const char gBattleScriptNativeTable[];
extern s32 ScriptVm_DispatchNativeFunction(s32, s32, const char *, s32);
extern void BattleScript_DispatchSecondaryNativeOrGameData(s32, s32);

void BattleScript_DispatchNative(s32 vm, s32 functionId)
{
    if (ScriptVm_DispatchNativeFunction(vm, functionId, gBattleScriptNativeTable, 0x73) < 0) {
        BattleScript_DispatchSecondaryNativeOrGameData(vm, functionId);
    }
}
