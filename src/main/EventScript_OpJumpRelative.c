#include "event_script_context.h"
s32 EventScript_OpJumpRelative(EventScriptContext *opcodeContext, u8 *command)
{
    s32 relativeOffset = command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24);
    opcodeContext->commandOffset += (s16)relativeOffset;
    return 0x10;
}
