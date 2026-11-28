#include "event_script_opcode.h"
extern void *Unit_ResolveSelector(s32 a);
extern s32 EventScript_QueueUnitAnimation(void *p, u32 a, u32 b, u32 c, s32 d, s32 e);
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 EventScript_OpQueueUnitAnimation(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    u8 b5 = cmd[5];
    void *p = Unit_ResolveSelector(cmd[2]);
    u8 b = (b5 >> 1) & 0x1f;
    u32 c = b5 & 1;
    s32 r = EventScript_QueueUnitAnimation(p, (u16)(cmd[3] | (cmd[4] << 8)), b, c, 0, 1);
    *(s32 *)(self + 8) = r;
    return 0x1c;
}
