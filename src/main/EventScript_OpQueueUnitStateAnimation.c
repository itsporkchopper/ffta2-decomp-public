#include "event_script_opcode.h"
extern s32 EventScript_QueueAllUnitStateAnimations(s32);
extern u32 Unit_ResolveSelector(u32);
extern s32 EventScript_QueueUnitStateAnimation(u32, s32);
#pragma opt_propagation off
s32 EventScript_OpQueueUnitStateAnimation(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    s32 r4 = 0;
    s32 f;
    f = command[3] != 0;
    if (command[2] == 0xff) {
        EventScript_QueueAllUnitStateAnimations(f);
    } else {
        r4 = EventScript_QueueUnitStateAnimation(Unit_ResolveSelector(command[2]), f);
        if (r4 == 0) return 0x10;
        if (command[3] == 2) return 0x10;
    }
    scriptView[2] = r4;
    return 0x1c;
}
