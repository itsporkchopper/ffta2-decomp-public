#include "event_script_opcode.h"
s32 EventScript_MeasureCommandBlock(u8 *firstCommand, u32 terminatingHandlerAddress)
{
    u8 *command = firstCommand;
    u32 opcode;
    do {
        opcode = (u16)(command[0] | (command[1] << 8));
        command += gEventScriptOpcodeTable[opcode].byteLength;
    } while (terminatingHandlerAddress != (u32)gEventScriptOpcodeHandlers[opcode].handler);
    return command - firstCommand;
}
