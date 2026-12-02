#include "event_script_opcode.h"
#include "event_script_task.h"
s32 EventScript_OpForkAnonymousThread(EventScriptContext *opcodeContext, u8 *command)
{
    EventScript_Fork(opcodeContext, (command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24)) + gEventScriptOpcodeTable[command[0] | (command[1] << 8)].byteLength, 0x80);
    return 0x10;
}
