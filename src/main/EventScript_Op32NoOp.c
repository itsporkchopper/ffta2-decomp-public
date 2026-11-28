#include "event_script_opcode.h"
extern void EventScript_NoOpHookForOpcode32(u32, u32);
s32 EventScript_Op32NoOp(EventScriptContext *scriptContext, u8 *command)
{
    EventScript_NoOpHookForOpcode32(command[2], command[3]);
    return 0x10;
}
