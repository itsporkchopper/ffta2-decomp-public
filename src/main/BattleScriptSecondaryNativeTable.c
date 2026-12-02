#include "script_vm_native.h"

extern ScriptVmNativeFunction BattleScriptNative_Op730NoOp;
extern ScriptVmNativeFunction BattleScriptNative_Op731NoOp;
extern ScriptVmNativeFunction Battle_ClearArrowFrameAndInstancesCallback;
extern ScriptVmNativeFunction BattleScriptNative_Op733NoOp;
extern ScriptVmNativeFunction BattleScriptNative_Op734NoOp;

const ScriptVmNativeEntry gBattleScriptSecondaryNativeDispatchEntries[] = {
    { 0x730, BattleScriptNative_Op730NoOp },
    { 0x731, BattleScriptNative_Op731NoOp },
    { 0x732, Battle_ClearArrowFrameAndInstancesCallback },
    { 0x733, BattleScriptNative_Op733NoOp },
    { 0x734, BattleScriptNative_Op734NoOp },
};
