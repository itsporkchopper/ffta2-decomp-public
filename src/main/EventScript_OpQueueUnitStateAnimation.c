#include "event_script_context.h"
extern s32 EventScript_QueueAllUnitStateAnimations(s32);
extern u32 Unit_ResolveSelector(u32);
extern s32 EventScript_QueueUnitStateAnimation(u32, s32);
#pragma opt_propagation off
s32 EventScript_OpQueueUnitStateAnimation(EventScriptContext *opcodeContext, u8 *command)
{
    s32 unit = 0;
    s32 f;
    f = command[3] != 0;
    if (command[2] == 0xff) {
        EventScript_QueueAllUnitStateAnimations(f);
    } else {
        unit = EventScript_QueueUnitStateAnimation(Unit_ResolveSelector(command[2]), f);
        if (unit == 0) return 0x10;
        if (command[3] == 2) return 0x10;
    }
    opcodeContext->waitValue = unit;
    return 0x1c;
}
