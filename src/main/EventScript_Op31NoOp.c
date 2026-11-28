#include "event_script_opcode.h"
extern void EventScript_NoOpHookForOpcode31(u32, u32, s32);
s32 EventScript_Op31NoOp(EventScriptContext *scriptContext, u8 *command)
{
    EventScript_NoOpHookForOpcode31(command[2], command[3], -1);
    return 0x10;
}
