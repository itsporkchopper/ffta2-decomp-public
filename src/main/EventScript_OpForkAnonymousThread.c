#include "event_script_opcode.h"
extern void EventScript_Fork(void *a, u32 b, u32 c);
s32 EventScript_OpForkAnonymousThread(void *context, u8 *command)
{
    EventScript_Fork(context, (command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24)) + gEventScriptOpcodeTable[command[0] | (command[1] << 8)].byteLength, 0x80);
    return 0x10;
}
