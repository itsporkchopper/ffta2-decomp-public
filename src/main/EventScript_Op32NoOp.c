#include "event_script_opcode.h"
extern void EventScript_NoOpHookForOpcode32(u32, u32);
s32 EventScript_Op32NoOp(EventScriptContext *o, u8 *p)
{
    EventScript_NoOpHookForOpcode32(p[2], p[3]);
    return 0x10;
}
