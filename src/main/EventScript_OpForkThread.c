#include "event_script_opcode.h"
#include "event_script_task.h"
s32 EventScript_OpForkThread(EventScriptContext *opcodeContext, u8 *command)
{
    EventScript_Fork(opcodeContext, (command[3] | (command[4] << 8) | (command[5] << 16) | (command[6] << 24)) + gEventScriptOpcodeTable[command[0] | (command[1] << 8)].byteLength, command[2]);
    return 0x10;
}
