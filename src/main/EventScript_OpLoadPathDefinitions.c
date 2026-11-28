#include "event_script_opcode.h"
extern void EventPath_LoadDefinitions(u32);
s32 EventScript_OpLoadPathDefinitions(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *contextWords = (u32 *)opcodeContext;
    u32 commandByteLength = gEventScriptOpcodeTable[command[0] | (command[1] << 8)].byteLength;
    u32 relativePathOffset = command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24);
    EventPath_LoadDefinitions((relativePathOffset + commandByteLength) + (contextWords[5] + contextWords[4]));
    return 0x10;
}
