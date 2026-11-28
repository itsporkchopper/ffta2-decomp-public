#include "event_script_opcode.h"
extern void EventScript_Enqueue(s32);
s32 EventScript_OpEnqueueScript(EventScriptContext *o, u8 *p)
{
    EventScript_Enqueue((s16)(p[2] | (p[3] << 8)));
    return 0x10;
}
