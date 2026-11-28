#include "event_script_opcode.h"

struct EventScriptContext { void *f0; u32 f4; u32 f8; u32 fc; u32 commandOffset; u8 *programBase; };
s32 EventScript_RunUntilYield(EventScriptContext *context)
{
    u32 opcode;
    s32 status;
    do {
        u8 *command = context->programBase + context->commandOffset;
        opcode = (u16)(command[0] | (command[1] << 8));
        status = gEventScriptOpcodeHandlers[opcode].handler(context, command);
        context->commandOffset += gEventScriptOpcodeTable[opcode].byteLength;
    } while (status == 0x10);
    return status;
}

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
