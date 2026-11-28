#include "event_script_opcode.h"
extern s32 EventScript_QueueAllUnitStateAnimations(s32);
extern u32 Unit_ResolveSelector(u32);
extern s32 EventScript_QueueUnitStateAnimation(u32, s32);
#pragma opt_propagation off
s32 EventScript_OpQueueUnitStateAnimation(EventScriptContext *opcodeContext, u8 *p)
{
    u32 *o = (u32 *)opcodeContext;
    s32 r4 = 0;
    s32 f;
    f = p[3] != 0;
    if (p[2] == 0xff) {
        EventScript_QueueAllUnitStateAnimations(f);
    } else {
        r4 = EventScript_QueueUnitStateAnimation(Unit_ResolveSelector(p[2]), f);
        if (r4 == 0) return 0x10;
        if (p[3] == 2) return 0x10;
    }
    o[2] = r4;
    return 0x1c;
}
