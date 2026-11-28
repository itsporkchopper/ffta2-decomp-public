#include "script_vm_native.h"

extern ScriptVmNativeFunction BattleScriptNative_Op730ReturnTwo;
extern ScriptVmNativeFunction BattleScriptNative_Op731ReturnTwo;
extern ScriptVmNativeFunction Battle_ClearArrowFrameAndInstancesCallback;
extern ScriptVmNativeFunction BattleScriptNative_Op733ReturnTwo;
extern ScriptVmNativeFunction BattleScriptNative_Op734ReturnTwo;

const ScriptVmNativeEntry gBattleScriptSecondaryNativeDispatchEntries[] = {
    { 0x730, BattleScriptNative_Op730ReturnTwo },
    { 0x731, BattleScriptNative_Op731ReturnTwo },
    { 0x732, Battle_ClearArrowFrameAndInstancesCallback },
    { 0x733, BattleScriptNative_Op733ReturnTwo },
    { 0x734, BattleScriptNative_Op734ReturnTwo },
};
