#include "event_script_opcode.h"
extern void EventScript_Fork(void *a, u32 b, u32 c);
s32 EventScript_OpForkThread(EventScriptContext *opcodeContext, u8 *command)
{
    void *context = (void *)opcodeContext;
    EventScript_Fork(context, (command[3] | (command[4] << 8) | (command[5] << 16) | (command[6] << 24)) + gEventScriptOpcodeTable[command[0] | (command[1] << 8)].byteLength, command[2]);
    return 0x10;
}
