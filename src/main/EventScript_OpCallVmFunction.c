#include "event_script_opcode.h"
#pragma opt_lifetimes off
extern s32 EventScript_GetVm(void);
extern u32 Unit_ResolveSelector(u32 a);
extern void ScriptVm_PushArguments(s32 a, const void *fmt, u32 b, u32 c, s32 d, s32 e, s32 f);
extern void ScriptVm_CallFunction(s32 a, u32 b, u32 c);
extern void EventScript_SetResult(void);
extern const char gEventScriptCallVmFunctionArgumentFormat[];
s32 EventScript_OpCallVmFunction(EventScriptContext *self, u8 *command) {
    u32 b;
    s32 h;
    u32 a;
    u32 id;
    s16 x, y, z;
    a = 0; b = 0;
    if (EventScript_GetVm() == -1) return 0x10;
    h = EventScript_GetVm();
    x = command[5] | (command[6] << 8);
    y = command[7] | (command[8] << 8);
    z = command[9] | (command[10] << 8);
    id = command[2];
    if (command[3] != 0) a = Unit_ResolveSelector(command[3]);
    if (command[4] != 0) b = Unit_ResolveSelector(command[4]);
    ScriptVm_PushArguments(h, gEventScriptCallVmFunctionArgumentFormat, a, b, x, y, z);
    ScriptVm_CallFunction(h, id, 1);
    EventScript_SetResult();
    return 0x10;
}
