#include "event_script_opcode.h"
#pragma opt_lifetimes off
extern s32 EventScript_GetVm(void);
extern u32 Unit_ResolveSelector(u32 a);
extern void ScriptVm_PushArguments(s32 a, const void *fmt, u32 b, u32 c, s32 d, s32 e, s32 f);
extern void ScriptVm_CallFunction(s32 a, u32 b, u32 c);
extern void EventScript_SetResult(void);
extern const char gEventScriptCallVmFunctionArgumentFormat[];
s32 EventScript_OpCallVmFunction(EventScriptContext *self, u8 *p) {
    u32 b;
    s32 h;
    u32 a;
    u32 id;
    s16 x, y, z;
    a = 0; b = 0;
    if (EventScript_GetVm() == -1) return 0x10;
    h = EventScript_GetVm();
    x = p[5] | (p[6] << 8);
    y = p[7] | (p[8] << 8);
    z = p[9] | (p[10] << 8);
    id = p[2];
    if (p[3] != 0) a = Unit_ResolveSelector(p[3]);
    if (p[4] != 0) b = Unit_ResolveSelector(p[4]);
    ScriptVm_PushArguments(h, gEventScriptCallVmFunctionArgumentFormat, a, b, x, y, z);
    ScriptVm_CallFunction(h, id, 1);
    EventScript_SetResult();
    return 0x10;
}
