#include "event_script_opcode.h"
extern void EventPath_Concatenate(u32, u32, u32);
s32 EventScript_OpConcatenatePaths(EventScriptContext *scriptContext, u8 *command)
{
    EventPath_Concatenate(command[2] & 0xf, command[3] & 0xf, (command[3] >> 4) & 0xf);
    return 0x10;
}
