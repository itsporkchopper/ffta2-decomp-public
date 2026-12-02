#include "event_script_opcode.h"
#include "script_vm.h"
#pragma opt_lifetimes off
extern s32 EventScript_GetVm(void);
extern u32 Unit_ResolveSelector(u32 selector);
extern void EventScript_SetResult(u32 scriptResult);
extern const char gEventScriptCallVmFunctionArgumentFormat[];
s32 EventScript_OpCallVmFunction(EventScriptContext *self, u8 *command) {
    u32 secondUnit;
    ScriptVm *scriptVm;
    u32 firstUnit;
    u32 functionId;
    s16 x, y, z;
    firstUnit = 0; secondUnit = 0;
    if (EventScript_GetVm() == -1) return 0x10;
    scriptVm = (ScriptVm *)EventScript_GetVm();
    x = command[5] | (command[6] << 8);
    y = command[7] | (command[8] << 8);
    z = command[9] | (command[10] << 8);
    functionId = command[2];
    if (command[3] != 0) firstUnit = Unit_ResolveSelector(command[3]);
    if (command[4] != 0) secondUnit = Unit_ResolveSelector(command[4]);
    ScriptVm_PushArguments(scriptVm, gEventScriptCallVmFunctionArgumentFormat, firstUnit, secondUnit, x, y, z);
    EventScript_SetResult(ScriptVm_CallFunction(scriptVm, functionId, 1));
    return 0x10;
}
