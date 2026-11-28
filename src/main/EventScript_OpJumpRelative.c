#include "event_script_opcode.h"
s32 EventScript_OpJumpRelative(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    s32 v = command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24);
    scriptView[4] += (s16)v;
    return 0x10;
}
