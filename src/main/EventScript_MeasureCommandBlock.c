#include "event_script_opcode.h"
s32 EventScript_MeasureCommandBlock(u8 *firstCommand, EventScriptOpcodeHandler terminatingHandler)
{
    u8 *command = firstCommand;
    u32 opcode;
    do {
        opcode = (u16)(command[0] | (command[1] << 8));
        command += gEventScriptOpcodeTable[opcode].byteLength;
    } while (terminatingHandler != gEventScriptOpcodeHandlers[opcode].handler);
    return command - firstCommand;
}
