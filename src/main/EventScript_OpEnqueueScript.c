#include "event_script_opcode.h"
extern void EventScript_Enqueue(s32);
s32 EventScript_OpEnqueueScript(EventScriptContext *scriptContext, u8 *command)
{
    EventScript_Enqueue((s16)(command[2] | (command[3] << 8)));
    return 0x10;
}
